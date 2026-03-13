@echo off
set PATH=C:\MSYS2\ucrt64\bin;C:\MSYS2\mingw64\bin;%PATH%
echo Compiling Hostel Management System...
gcc main.c ui.c data.c student.c -o HostelManager.exe
if %ERRORLEVEL% EQU 0 (
    echo Compilation Successful!
    echo Running application...
    HostelManager.exe
) else (
    echo Compilation Failed!
)
pause
