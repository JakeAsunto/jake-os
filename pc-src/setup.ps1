# setup.ps1 - Initial setup script
Write-Host "Setting up My OS development environment..." -ForegroundColor Cyan

# Create directories
New-Item -ItemType Directory -Force -Path "build" | Out-Null
New-Item -ItemType Directory -Force -Path "boot" | Out-Null
New-Item -ItemType Directory -Force -Path "kernel" | Out-Null

Write-Host "Directory structure created!" -ForegroundColor Green
Write-Host ""
Write-Host "Next steps:" -ForegroundColor Yellow
Write-Host "1. Make sure MSYS2 is installed at C:\msys64"
Write-Host "2. In MSYS2, run: pacman -S mingw-w64-x86_64-gcc nasm make qemu mingw-w64-x86_64-xorriso"
Write-Host "3. Run .\build.ps1 to build"
Write-Host "4. Run .\run.ps1 to start in QEMU"