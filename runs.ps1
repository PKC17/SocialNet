# PowerShell script to compile and run a C++ file

param (
    [string]$File
)

if (-not $File) {
    Write-Host "Usage: ./run_cpp.ps1 <filename.cpp>" -ForegroundColor Yellow
    exit 1
}

Write-Host "Compiling $File ..." -ForegroundColor Cyan

# Compile using g++
g++ -std=c++20 $File -o runs.exe
if ($LASTEXITCODE -ne 0) {
    Write-Host "Compilation failed." -ForegroundColor Red
    exit 1
}

Write-Host "Compilation successful." -ForegroundColor Green
Write-Host "-----------------------------"

# Run the compiled program
./runs.exe