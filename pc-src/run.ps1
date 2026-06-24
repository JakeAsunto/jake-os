# run.ps1 - Run in QEMU
Write-Host "Starting QEMU..." -ForegroundColor Cyan

# Check for MSYS2
$msysPath = "C:\msys64\usr\bin"
if (Test-Path $msysPath) {
    $env:Path = "$msysPath;$env:Path"
}

# Run QEMU
qemu-system-i386 -cdrom build/myos.iso -m 128M

if ($LASTEXITCODE -eq 0) {
    Write-Host "QEMU exited normally" -ForegroundColor Green
} else {
    Write-Host "QEMU error! Make sure you have QEMU installed" -ForegroundColor Red
    Write-Host "Install with: pacman -S mingw-w64-x86_64-qemu" -ForegroundColor Yellow
}