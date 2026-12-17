param([switch]$PackageOnly, [switch]$RefreshResources, [string]$Sdk="D:\CupheadProyecto\AndroidSDK")
$ErrorActionPreference="Stop"
$root=(Resolve-Path "$PSScriptRoot\..\..").Path
$out="$root\builds\android"
$bt="$Sdk\bt"
$jar="$Sdk\android-35\android.jar"
$env:TEMP="$Sdk\tmp"
$env:TMP=$env:TEMP
$env:SDL_ROOT="$Sdk\SDL2-2.32.10".Replace('\','/')
$env:NDK_PROJECT_PATH=$null
function Invoke-AndroidStep([string]$Exe,[string[]]$Options){
    & $Exe @Options
    if($LASTEXITCODE){throw "$Exe exit $LASTEXITCODE"}
}
Push-Location $PSScriptRoot
try {
    if(!$PackageOnly){
        Invoke-AndroidStep cargo @('build','--release','--target','aarch64-linux-android','--manifest-path',"$root\core\Cargo.toml")
        Invoke-AndroidStep "$Sdk\android-ndk-r27c\ndk-build.cmd" @('NDK_PROJECT_PATH=.','APP_BUILD_SCRIPT=Android.mk','NDK_APPLICATION_MK=Application.mk','-j6')
    }
    if($RefreshResources -or !(Test-Path "$out\package\files.txt") -or !(Test-Path "$out\recursos.zip")){
        Invoke-AndroidStep python @('resources.py')
    }
    $work="$Sdk\tmp\build-$([guid]::NewGuid())"
    New-Item -ItemType Directory "$work\classes","$work\dex" | Out-Null
    $sources=(Get-ChildItem "$env:SDL_ROOT/android-project/app/src/main/java","$PSScriptRoot/java" -Recurse -Filter *.java).FullName
    Invoke-AndroidStep javac (@('-encoding','UTF-8','-source','8','-target','8','-Xlint:-options','-classpath',$jar,'-d',"$work\classes") + $sources)
    Invoke-AndroidStep jar @('cf',"$work\app.jar",'-C',"$work\classes",'.')
    Invoke-AndroidStep java @('-cp',"$bt\lib\d8.jar",'com.android.tools.r8.D8','--min-api','24','--lib',$jar,'--output',"$work\dex","$work\app.jar")
    Invoke-AndroidStep "$bt\aapt2.exe" @('link','-I',$jar,'--manifest','AndroidManifest.xml','-A',"$out\package",'-o',"$work\app.apk")
    Invoke-AndroidStep python @('pack.py',$work)
    Invoke-AndroidStep "$bt\zipalign.exe" @('-f','-P','16','4',"$work\app.apk","$work\aligned.apk")
    $key="$Sdk\local-debug.p12"
    if(!(Test-Path $key)){
        Invoke-AndroidStep keytool @('-genkeypair','-keystore',$key,'-storetype','PKCS12','-storepass','android','-alias','androiddebugkey','-keyalg','RSA','-keysize','2048','-validity','10000','-dname','CN=Local Android Debug')
    }
    $apk="$out\CupheadRust-arm64.apk"
    Invoke-AndroidStep java @('-jar',"$bt\lib\apksigner.jar",'sign','--ks',$key,'--ks-pass','pass:android','--out',$apk,"$work\aligned.apk")
    Invoke-AndroidStep java @('-jar',"$bt\lib\apksigner.jar",'verify','--verbose',$apk)
    Invoke-AndroidStep "$bt\zipalign.exe" @('-c','-P','16','4',$apk)
    Write-Host $apk
} finally { Pop-Location }
