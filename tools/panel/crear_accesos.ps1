# Ejecutar desde el repositorio. Solo actualiza accesos gestionados por el panel.
$ErrorActionPreference='Stop'
$root=(Resolve-Path "$PSScriptRoot\..\..").Path
$base=(Resolve-Path "$root\..\..").Path
$hub=Join-Path $base 'Herramientas'
$pc=Join-Path $base 'ConsolaPSP'
$shell=New-Object -ComObject WScript.Shell
function Add-PanelLink([string]$Name,[string]$Target,[string]$Arguments='') {
    if (!(Test-Path -LiteralPath $Target)) { Write-Warning "No existe $Target"; return }
    $file=Join-Path $hub "$Name.lnk"
    [void][IO.Directory]::CreateDirectory([IO.Path]::GetDirectoryName($file))
    $link=$shell.CreateShortcut($file)
    $link.TargetPath=$Target
    $link.WorkingDirectory=$root
    $link.Arguments=$Arguments
    $link.Save()
}
Add-PanelLink '00 ABRIR PANEL' (Get-Command pythonw.exe).Source ('"'+$PSScriptRoot+'\panel.py"')
Add-PanelLink '01 LEEME - Guia paso a paso' "$PSScriptRoot\GUIA.txt"
Add-PanelLink '02 PSP Live\Monitor USB' "$pc\Consola PSP.cmd"
Add-PanelLink '02 PSP Live\PSPLink' "$pc\psplink"
Add-PanelLink '02 PSP Live\Archivos servidos por USB' "$pc\host"
Add-PanelLink '02 PSP Live\Manual tecnico' "$root\tools\psp_live.md"
Add-PanelLink '03 Grabaciones y Steam\Tomas PSP' "$pc\registros\tomas"
Add-PanelLink '03 Grabaciones y Steam\Trazas Steam' "$root\core\src\tests\traces"
Add-PanelLink '03 Grabaciones y Steam\Golden Master Mod' "$root\tools\GoldenMasterMod"
Add-PanelLink '03 Grabaciones y Steam\AVCheck' "$root\tools\avcheck"
Add-PanelLink '04 Rendimiento y capturas\Sesiones' "$pc\registros"
Add-PanelLink '04 Rendimiento y capturas\Cuadros lentos' "$pc\registros\detalle"
Add-PanelLink '04 Rendimiento y capturas\Fotos' "$pc\registros\capturas"
Add-PanelLink '04 Rendimiento y capturas\Fotos por tick' "$pc\registros\capturas\ticks"
Add-PanelLink '04 Rendimiento y capturas\Historial anterior' "$root\..\sesiones"
Add-PanelLink '04 Rendimiento y capturas\Video y OBS - visor externo' "$base\CapturaUSB"
Add-PanelLink '05 Compilacion\Resultados' "$root\builds"
Add-PanelLink '05 Compilacion\Instalador' "$root\installer"
Add-PanelLink '05 Compilacion\SDK de Android' "$base\AndroidSDK"
Add-PanelLink '05 Compilacion\Android' "$root\platforms\android"
Add-PanelLink '06 Proyecto\Repositorio' $root
Add-PanelLink '06 Proyecto\Bitacora' "$root\BITACORA_IA.md"
Add-PanelLink '06 Proyecto\Estado' "$root\PROJECT_STATE.md"
Add-PanelLink '06 Proyecto\Optimizaciones' "$root\OPTIMIZATIONS.md"
Add-PanelLink '06 Proyecto\Codigo del panel' $PSScriptRoot
Add-PanelLink '07 Avanzado\Todos los scripts' "$root\tools"
Add-PanelLink '07 Avanzado\Utilidades de PSP' "$root\platforms\psp"
# Enlaces al texto, nunca ejecutar empaquetadores con doble clic.
$editor="$env:WINDIR\System32\notepad.exe"
foreach($dir in 'tools','platforms\psp','platforms\android','tools\avcheck') {
    foreach($script in Get-ChildItem -LiteralPath "$root\$dir" -File) {
        if($script.Extension -notin '.py','.cmd','.bat','.ps1','.cpp'){continue}
        $group=switch -Regex ($script.Name) {
            '^(pack|repack|reorder|stage_)' {'Recursos';break}
            '^(test|verify|check|audit|compare|psp_audit|psp_compare)' {'Pruebas y auditoria';break}
            '^(psp_|steam_)' {'Consola y controles';break}
            default {'Analisis y generacion'}
        }
        Add-PanelLink "07 Avanzado\$group\$(Split-Path $dir -Leaf) - $($script.Name)" $editor ('"'+$script.FullName+'"')
    }
}
Write-Output $hub
