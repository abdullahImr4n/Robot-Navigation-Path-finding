$ErrorActionPreference = 'Stop'
Push-Location $PSScriptRoot
try {
    & cmake -S . -B build -A x64
    if ($LASTEXITCODE -ne 0) { throw 'CMake configuration failed.' }
    & cmake --build build --config Release
    if ($LASTEXITCODE -ne 0) { throw 'Build failed.' }
    & ctest --test-dir build -C Release --output-on-failure
    if ($LASTEXITCODE -ne 0) { throw 'Tests failed.' }
    Write-Host 'Build and tests completed. Run build\Release\RobotNavigation3D.exe'
} finally {
    Pop-Location
}
