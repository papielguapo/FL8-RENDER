@echo off
setlocal
cd /d "%~dp0"
for /f "usebackq tokens=*" %%i in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -requires Microsoft.VisualStudio.Component.VC.Tools.x86.x64 -property installationPath`) do set "FL8VSROOT=%%i"
if not defined FL8VSROOT (
  echo Visual Studio C++ x86/x64 tools not found.
  exit /b 2
)
call "%FL8VSROOT%\VC\Auxiliary\Build\vcvars32.bat" >nul
cl /nologo /EHsc /std:c++17 /O2 /MT Engine.cpp /Fe:FL8RenderEngine.exe user32.lib gdi32.lib ole32.lib advapi32.lib
exit /b %errorlevel%
