# build.ps1 - PowerShell build script
Write-Host "Building My OS..." -ForegroundColor Cyan

# Create build directory if it doesn't exist
New-Item -ItemType Directory -Force -Path "build" | Out-Null

# Check if we're in MSYS2
$msysPath = "C:\msys64\usr\bin"
if (Test-Path $msysPath) {
    $env:Path = "$msysPath;$env:Path"
}

# Build using make
Write-Host "Running Make..." -ForegroundColor Yellow
make -f Makefile.win clean
make -f Makefile.win all

if ($LASTEXITCODE -eq 0) {
    Write-Host "Build successful! 🎉" -ForegroundColor Green
    Write-Host "ISO created: build/myos.iso" -ForegroundColor White
} else {
    Write-Host "Build failed! 😢" -ForegroundColor Red
}