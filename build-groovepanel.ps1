param(
    [string]$ConfigurePreset = "msvc-x64",
    [string]$BuildPreset     = "msvc-x64",
    [string[]]$Targets       = @("GroovePanelFX","groove_bench"),
    [switch]$Reconfigure
)

$ErrorActionPreference = "Stop"

# Finn repo-root ut fra hvor scriptet ligger
$ScriptDir = Split-Path -Parent $MyInvocation.MyCommand.Path
$Root      = $ScriptDir
$PluginDir = Join-Path $Root "plugin"

if (!(Test-Path $PluginDir)) {
    throw "Fant ikke plugin-mappen på $PluginDir. Sørg for at scriptet ligger i repo-roten."
}

Write-Host "Root:        $Root"
Write-Host "Plugin dir:  $PluginDir"
Write-Host "Preset(cfg): $ConfigurePreset"
Write-Host "Preset(bld): $BuildPreset"
Write-Host ""

# Finn binaryDir fra CMakePresets.json (for å kunne slette build-katalog ved -Reconfigure)
$PresetsFile = Join-Path $PluginDir "CMakePresets.json"
if (!(Test-Path $PresetsFile)) {
    throw "Fant ikke CMakePresets.json i plugin-mappen."
}

$presetsJson = Get-Content $PresetsFile -Raw | ConvertFrom-Json

$binaryDir = $null
foreach ($p in $presetsJson.configurePresets) {
    if ($p.name -eq $ConfigurePreset) {
        # CMake bruker ${sourceDir} i preset; erstatt med faktisk plugin-dir
        $binaryDir = $p.binaryDir.Replace('${sourceDir}', $PluginDir)
        break
    }
}

if ($Reconfigure -and $binaryDir -and (Test-Path $binaryDir)) {
    Write-Host "Sletter eksisterende build-katalog: $binaryDir" -ForegroundColor Yellow
    Remove-Item -Recurse -Force $binaryDir
}

Push-Location $PluginDir
try {
    Write-Host "== CMake configure ==" -ForegroundColor Cyan
    cmake --preset $ConfigurePreset
    if ($LASTEXITCODE -ne 0) {
        throw "cmake configure feilet (preset=$ConfigurePreset)."
    }

    Write-Host ""
    Write-Host "== CMake build ==" -ForegroundColor Cyan

    if ($Targets.Count -gt 0) {
        foreach ($t in $Targets) {
            Write-Host "Bygger target: $t" -ForegroundColor Green
            cmake --build --preset $BuildPreset --target $t
            if ($LASTEXITCODE -ne 0) {
                throw "Build feilet for target $t (preset=$BuildPreset)."
            }
        }
    }
    else {
        Write-Host "Bygger alle standard-targets for preset $BuildPreset" -ForegroundColor Green
        cmake --build --preset $BuildPreset
        if ($LASTEXITCODE -ne 0) {
            throw "Build feilet (preset=$BuildPreset)."
        }
    }

    Write-Host ""
    Write-Host "== BUILD OK ==" -ForegroundColor Green
}
catch {
    Write-Host ""
    Write-Host "== BUILD FEIL ==" -ForegroundColor Red
    Write-Host $_.Exception.Message -ForegroundColor Red
    exit 1
}
finally {
    Pop-Location
}
