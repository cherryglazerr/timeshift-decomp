@echo off
rem Set up the VS2005 compiler for the build scripts and resolve cl/link by full path.
rem Called by tools\build.bat, tools\ltcgbuild.bat and tools\flagsearch.py, after cfg.py
rem has set TS_VCVARS. Sets TS_CL and TS_LINK (full paths under %VCINSTALLDIR%\bin).
rem Fails unless cl reports version 14.00.50727.762 and link reports 8.00.50727, so a stray
rem cl.bat / cl.exe / link.exe in the repo, the current folder or PATH is never used.
rem The CL / _CL_ / LINK / _LINK_ variables (extra options the tools read) are cleared.
set "CL="
set "_CL_="
set "LINK="
set "_LINK_="
set "TS_CL="
set "TS_LINK="
if not defined TS_VCVARS goto novcvars
call "%TS_VCVARS%" >nul
if errorlevel 1 goto novcvars
if not defined VCINSTALLDIR goto novcdir
set "TS_CL=%VCINSTALLDIR%\bin\cl.exe"
set "TS_LINK=%VCINSTALLDIR%\bin\link.exe"
if not exist "%TS_CL%" goto nocl
if not exist "%TS_LINK%" goto nocl
"%TS_CL%" 2>&1 | findstr /c:"Version 14.00.50727.762 " >nul
if errorlevel 1 goto badcl
"%TS_LINK%" 2>&1 | findstr /c:"Version 8.00.50727." >nul
if errorlevel 1 goto badlink
exit /b 0

:novcvars
echo Could not run vcvars. Check the vcvars line in config.ini.
exit /b 1
:novcdir
echo vcvars did not set VCINSTALLDIR. Check the vcvars line in config.ini.
exit /b 1
:nocl
echo cl.exe or link.exe not found under "%VCINSTALLDIR%\bin".
exit /b 1
:badcl
echo REFUSED: "%TS_CL%" is not cl 14.00.50727.762. Its banner:
"%TS_CL%" 2>&1 | findstr /c:"Version"
exit /b 1
:badlink
echo REFUSED: "%TS_LINK%" is not link 8.00.50727. Its banner:
"%TS_LINK%" 2>&1 | findstr /c:"Version"
exit /b 1
