
Write-Host "Building ATM Cash Dispatch Tracker..."

g++ src/main.cpp -o ATM_System.exe

if ($LASTEXITCODE -eq 0) {
    Write-Host "Build successful!"
    Write-Host "Starting ATM System..."
    .\ATM_System.exe
}
else {
    Write-Host "Build failed. Check compiler errors."
}
