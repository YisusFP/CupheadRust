param([string]$Revision="R14",[string]$BuildDir="$PSScriptRoot\..\builds\psp",[string]$Manifest)
$ErrorActionPreference='Stop'
if (!$Manifest) {$Manifest="$PSScriptRoot\manifests\isla1-$Revision-sha256.txt"}
$boot="$BuildDir\EBOOT.PBP"
$sha=[System.Security.Cryptography.SHA256]::Create()
try {$hash=[BitConverter]::ToString($sha.ComputeHash([IO.File]::ReadAllBytes($boot))).Replace("-","")} finally {$sha.Dispose()}
if ((Get-Content $Manifest) -notcontains "$hash  EBOOT.PBP") {throw "EBOOT no corresponde al manifiesto"}
if ($Revision -notmatch '^R[0-9]+$'){throw "Revisión inválida"}
Set-Content "$PSScriptRoot\revision.txt" $Revision -Encoding ascii
& "$env:windir\Microsoft.NET\Framework64\v4.0.30319\csc.exe" /nologo /target:winexe /optimize+ /codepage:65001 /r:System.IO.Compression.dll /r:System.IO.Compression.FileSystem.dll "/resource:$Manifest,files" "/resource:$boot,boot" "/resource:$PSScriptRoot\revision.txt,revision" "/out:$PSScriptRoot\CupheadRust-Setup.exe" "$PSScriptRoot\Setup.cs"
if ($LASTEXITCODE) {throw 'Falló la compilación'}
