@echo off
setlocal
cd /d "%~dp0"
for /f "usebackq delims=" %%V in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSROOT=%%V"
if not defined VSROOT exit /b 1
call "%VSROOT%\Common7\Tools\VsDevCmd.bat" -arch=x64 -host_arch=x64 >nul || exit /b 1
if not exist out mkdir out
cl /nologo /std:c++20 /W4 /WX /O2 /MT /LD /EHsc /Foout\hawkeye.obj hawkeye.cpp /link /Brepro /INCREMENTAL:NO /OUT:out\hawkeye_lmb.dll bcrypt.lib
if errorlevel 1 exit /b 1
cl /nologo /std:c++20 /W4 /WX /O2 /MT /EHsc /Foout\curve_tests.obj /Feout\curve_tests.exe curve_tests.cpp
if errorlevel 1 exit /b 1
out\curve_tests.exe
exit /b %errorlevel%
