@echo off
setlocal
cd /d "%~dp0"
for /f "usebackq delims=" %%V in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "VSROOT=%%V"
if not defined VSROOT exit /b 1
call "%VSROOT%\Common7\Tools\VsDevCmd.bat" -arch=x64 -host_arch=x64 >nul || exit /b 1
if not defined VISE_SDK (
  echo Set VISE_SDK to the external VISE/ViceHook SDK root before building.
  exit /b 2
)
if not exist out mkdir out
cl /nologo /std:c++20 /W4 /WX /O2 /MT /EHsc /LD /I"%VISE_SDK%\inc" /Foout\hawkeye_vise.obj hawkeye_vise.cpp /link /Brepro /INCREMENTAL:NO /OUT:out\project_hawkeye_vise.asi "%VISE_SDK%\lib\ViceHook.lib"
if errorlevel 1 exit /b 1
cl /nologo /std:c++20 /W4 /WX /O2 /MT /EHsc /Foout\curve_tests.obj /Feout\curve_tests.exe curve_tests.cpp
if errorlevel 1 exit /b 1
out\curve_tests.exe
exit /b %errorlevel%
