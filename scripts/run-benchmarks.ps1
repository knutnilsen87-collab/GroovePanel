param(
  [string]$Preset = "msvc-x64",
  [string]$Target = "groove_bench"
)
Write-Host "Configuring with preset: $Preset"
cmake --preset $Preset
Write-Host "Building target: $Target"
cmake --build --preset $Preset --target $Target -j
Write-Host "Running bench..."
& "$PSScriptRoot\..\plugin\build-msvc-x64\groove_bench.exe"