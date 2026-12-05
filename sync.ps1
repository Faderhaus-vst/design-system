<#
    Kopiert das Designsystem (Ordner design\) in alle Projekte:

        .\sync.ps1

    Nur in bestimmte Projekte (z.B. während andere Sessions an anderen arbeiten):

        .\sync.ps1 -Only "PB Gain", "PB EQ"

    Danach im jeweiligen Projekt bauen, testen und mit dessen release.ps1 veröffentlichen.
#>
param([string[]] $Only)

$ErrorActionPreference = "Stop"
$source = Join-Path $PSScriptRoot "design"
$root = Split-Path $PSScriptRoot -Parent

# ShuffleFX fuehrt die Masse als eigene Tokens in src/gui/Theme.h (D-130) und braucht keine Kopie
$projects = @("Vst Host", "Audio Splitter", "Plugin Launcher", "Vocal Denoise", "Vocal Limiter", "Mikrowelle", "Hummingbird", "Vocal Compressor", "Noise Gate")

# Dazu alle PB-Plugins aus dem PB Kit ("PB Gain", "PB Chorus" ...), außer dem Kit selbst
$projects += Get-ChildItem $root -Directory -Filter "PB *" | Where-Object { $_.Name -ne "PB Kit" -and (Test-Path (Join-Path $_.FullName "design")) } | ForEach-Object { $_.Name }

if ($Only) { $projects = $projects | Where-Object { $Only -contains $_ } }

foreach ($p in $projects)
{
    $target = Join-Path (Join-Path $root $p) "design"
    if (-not (Test-Path (Join-Path $root $p))) { Write-Host "fehlt: $p" -ForegroundColor Yellow; continue }

    if (Test-Path $target) { Remove-Item $target -Recurse -Force }
    Copy-Item $source $target -Recurse
    # Zeilenenden CRLF (core.autocrlf = true): sonst warnt git "LF will be replaced by CRLF" und Skripte mit
    # $ErrorActionPreference = "Stop" brechen ab
    Get-ChildItem $target -Recurse -File -Include *.h, *.cpp, *.cmake, *.md, *.txt | ForEach-Object {
        $text = [IO.File]::ReadAllText($_.FullName)
        $crlf = $text -replace "`r?`n", "`r`n"
        if ($crlf -ne $text) { [IO.File]::WriteAllText($_.FullName, $crlf, (New-Object Text.UTF8Encoding $false)) }
    }
    # Zeitstempel auf jetzt, sonst baut MSBuild geänderte Dateien nicht neu (Copy-Item behält das alte Datum)
    Get-ChildItem $target -Recurse -File | ForEach-Object { $_.LastWriteTime = Get-Date }
    Write-Host "aktualisiert: $p"
}
