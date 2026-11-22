@echo off
rem Compile one source file with the project's flags and save an assembly listing.
rem Usage:  tools\build.bat src\somefile.cpp
rem cl is called by full path, after tools\vcenv.bat has checked its version.
setlocal
if "%~1"=="" (
  echo Usage: tools\build.bat src\somefile.cpp
  exit /b 2
)
for /f "usebackq tokens=1,* delims==" %%a in (`python "%~dp0cfg.py"`) do set "%%a=%%b"
if not exist "%TS_BUILD%" mkdir "%TS_BUILD%"
call "%~dp0vcenv.bat"
if errorlevel 1 exit /b 1
del /q "%TS_BUILD%\%~n1.clver" 2>nul
"%TS_CL%" /nologo %TS_FLAGS% %TS_INCLUDES% /FAcs /Fa"%TS_BUILD%\%~n1.asm" /Fo"%TS_BUILD%\%~n1.obj" "%~1"
if errorlevel 1 exit /b 1
rem The compiler banner next to the object, read by the verify tools for data\verified.csv.
"%TS_CL%" 2>&1 | findstr /c:"Version" > "%TS_BUILD%\%~n1.clver"
echo.
echo Built %TS_BUILD%\%~n1.obj  (listing with machine code: %TS_BUILD%\%~n1.asm)
