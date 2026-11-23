@echo off
rem Compile one source file with its flags and save an assembly listing.
rem Usage:  tools\build.bat src\somefile.cpp
rem The flags are config.ini [compiler] flags, or the file's own set when it has a
rem // @flags line (tools\cfg.py, tools\match.py). The exact flags used are written to
rem NAME.flags next to the object, read by the verify tools for data\verified.csv.
rem cl is called by full path, after tools\vcenv.bat has checked its version.
setlocal
if "%~1"=="" (
  echo Usage: tools\build.bat src\somefile.cpp
  exit /b 2
)
set "TS_FLAGERR="
for /f "usebackq tokens=1,* delims==" %%a in (`python "%~dp0cfg.py" "%~1"`) do set "%%a=%%b"
if defined TS_FLAGERR (
  echo %~1 has an invalid // @flags line; run python tools\verify.py on it to see why.
  exit /b 1
)
if not exist "%TS_BUILD%" mkdir "%TS_BUILD%"
call "%~dp0vcenv.bat"
if errorlevel 1 exit /b 1
del /q "%TS_BUILD%\%~n1.clver" "%TS_BUILD%\%~n1.flags" 2>nul
"%TS_CL%" /nologo %TS_FLAGS% %TS_INCLUDES% /FAcs /Fa"%TS_BUILD%\%~n1.asm" /Fo"%TS_BUILD%\%~n1.obj" "%~1"
if errorlevel 1 exit /b 1
rem The compiler banner and the flags next to the object, read by the verify tools.
"%TS_CL%" 2>&1 | findstr /c:"Version" > "%TS_BUILD%\%~n1.clver"
> "%TS_BUILD%\%~n1.flags" echo %TS_FLAGS%
echo.
echo Built %TS_BUILD%\%~n1.obj  (flags: %TS_FLAGS%; listing with machine code: %TS_BUILD%\%~n1.asm)
