# fix-and-build-many.ps1
param(
  [string]$Root      = "F:\Groovepanel",
  [string]$Preset    = "msvc-x64",
  [string]$Config    = "Debug",                 # Brukes for multi-config (VS) generators
  [string[]]$Targets = @("GroovePanelFX","GroovePanel","groove_bench"),
  [switch]$Reconfigure,                         # Slett build-katalog og kjør cmake på nytt
  [switch]$SkipFixes                            # Hopp over CMake/AppEditor.h-fiks
)

$ErrorActionPreference = "Stop"

$plugin    = Join-Path $Root "plugin"
$cmakeFile = Join-Path $plugin "CMakeLists.txt"
$srcDir    = Join-Path $plugin "Source"
$editorH   = Join-Path $srcDir "AppEditor.h"
$buildDir  = Join-Path $plugin "build-vs2022-x64"

$logsRoot  = Join-Path $plugin "build-logs"
$stamp     = Get-Date -Format "yyyyMMdd-HHmmss"
$logDir    = Join-Path $logsRoot $stamp
New-Item -ItemType Directory -Force -Path $logDir | Out-Null

Write-Host "== Start: fixes + build many ($Preset / $Config) ==" -ForegroundColor Cyan
Write-Host "Loggmappe: $logDir" -ForegroundColor DarkCyan

function Fix-CMake-And-Header {
  if ($SkipFixes) { return }

  if (!(Test-Path $cmakeFile)) { throw "Fant ikke $cmakeFile" }
  $cmake = Get-Content $cmakeFile -Raw
  $hasIncludeDirs = $cmake -match '(?m)^\s*include_directories\s*\(\s*\${JUCE_DIR}/modules\s*\)\s*$'
  $juceAddSub     = [regex]'(?m)^\s*add_subdirectory\s*\(\s*\${JUCE_DIR}.*\)\s*$'

  if (-not $hasIncludeDirs) {
    if ($juceAddSub.IsMatch($cmake)) {
      Write-Host "CMake: legger til include_directories(\${JUCE_DIR}/modules) etter add_subdirectory(\${JUCE_DIR} ...)" -ForegroundColor Green
      $cmake = $juceAddSub.Replace($cmake, { param($m) $m.Value + "`r`ninclude_directories(`${JUCE_DIR}/modules)" }, 1)
      Set-Content -Encoding UTF8 $cmakeFile $cmake
    } else {
      Write-Warning "Fant ikke add_subdirectory(\${JUCE_DIR} ...) i CMakeLists.txt. Legger include_directories på topp."
      $cmake = "include_directories(`${JUCE_DIR}/modules)`r`n" + $cmake
      Set-Content -Encoding UTF8 $cmakeFile $cmake
    }
  } else {
    Write-Host "CMake: include_directories(\${JUCE_DIR}/modules) finnes allerede." -ForegroundColor Yellow
  }

  if (Test-Path $editorH) {
    $h = Get-Content $editorH -Raw
    if ($h -notmatch '(?m)^\s*#\s*include\s*<\s*JuceHeader\.h\s*>') {
      Write-Host "AppEditor.h: legger til #include <JuceHeader.h>" -ForegroundColor Green
      $h = "#include <JuceHeader.h>`r`n" + $h
    } else {
      Write-Host "AppEditor.h: har allerede #include <JuceHeader.h>" -ForegroundColor Yellow
    }
    $before = $h
    $h = [regex]::Replace($h, '(?m)^\s*#\s*include\s*<\s*juce_gui_basics/juce_gui_basics\.h\s*>\s*\r?\n', '')
    $h = [regex]::Replace($h, '(?m)^\s*#\s*include\s*<\s*juce_audio_processors/juce_audio_processors\.h\s*>\s*\r?\n', '')
    if ($h -ne $before) {
      Write-Host "AppEditor.h: fjernet modul-inkluderinger (dekkes av JuceHeader.h)." -ForegroundColor Green
    }
    Set-Content -Encoding UTF8 $editorH $h
  } else {
    Write-Host "Fant ikke $editorH – hopper over header-fiks." -ForegroundColor Yellow
  }
}

function Ensure-Configured {
  if ($Reconfigure -and (Test-Path $buildDir)) {
    Write-Host "Sletter build-katalog: $buildDir" -ForegroundColor DarkCyan
    Remove-Item -Recurse -Force $buildDir
  }

  if (!(Test-Path $buildDir)) {
    Write-Host "Konfigurerer CMake preset: $Preset" -ForegroundColor Cyan
    Push-Location $plugin
    try { cmake --preset $Preset } finally { Pop-Location }
  }
}

function Build-Target([string]$t) {
  $log = Join-Path $logDir "$t.msbuild.log"
  Write-Host "== Bygger $t (logg: $log)" -ForegroundColor Cyan

  Push-Location $plugin
  try {
    # Viktig: bruk MSBuild-syntaks (/m /v:diag /fl /flp:...) etter "--"
    cmake --build --preset $Preset --target $t -- --maxcpucount /m /p:Configuration=$Config /v:diag /fl "/flp:logfile=$log;verbosity=diagnostic"
  } finally {
    Pop-Location
  }
  return $log
}

# --- Kjør ---
Fix-CMake-And-Header
Ensure-Configured

$built = @()
foreach ($t in $Targets) {
  try {
    $logFile = Build-Target $t
    Write-Host "OK: $t" -ForegroundColor Green
    $built += [pscustomobject]@{ Target = $t; Status = "OK"; Log = $logFile }
  }
  catch {
    Write-Host "FEIL på $t. Stopper videre bygg." -ForegroundColor Red
    $built += [pscustomobject]@{ Target = $t; Status = "FAILED"; Log = (Join-Path $logDir "$t.msbuild.log") }
    break
  }
}

Write-Host ""
Write-Host "== Oppsummering ==" -ForegroundColor Cyan
$built | ForEach-Object { Write-Host ("{0,-15} {1,-7} {2}" -f $_.Target, $_.Status, $_.Log) }

Write-Host ""
Write-Host "Loggfiler i: $logDir" -ForegroundColor DarkCyan
Write-Host "== Ferdig ==" -ForegroundColor Cyan
