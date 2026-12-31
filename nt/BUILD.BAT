@echo off
rem Native Windows NT (Win32) build script for FU Globals v0.99a (DIALGLO.DLL)
rem Override toolchain/SDK paths via environment variables:
rem   set BC5_DIR=C:\BC5
rem   set BC50_DIR=C:\BC50
rem   set WG_INC=C:\WGSDEV\INC
rem   set WG_LIB=C:\WGSDEV\LIB

if "%BC5_DIR%"=="" set BC5_DIR=C:\BC5
if "%BC50_DIR%"=="" set BC50_DIR=%BC5_DIR%
if "%WG_INC%"=="" set WG_INC=vendor\inc
if "%WG_LIB%"=="" set WG_LIB=vendor\lib

if not exist obj mkdir obj
if not exist out mkdir out

echo Compiling FU Globals v0.99a NT with %BC5_DIR%\BIN\BCC32.EXE ...
%BC5_DIR%\BIN\BCC32.EXE -c -3 -Od -k- -a4 -d -K -w- -DGCWINNT -Isrc -I%WG_INC% -I%BC5_DIR%\INCLUDE -nobj src\DIALGLO.C src\FUEDIT.C src\FUGRAM.C src\FURTKS.C src\FUTVAR.C
if errorlevel 1 goto fail

echo Linking out\DIALGLO.DLL with %BC50_DIR%\BIN\TLINK32.EXE ...
echo -V3.10 -Tpd -ap -m -s -L%BC50_DIR%\LIB %BC50_DIR%\LIB\c0d32.obj+obj\DIALGLO.obj+obj\FUEDIT.obj+obj\FUGRAM.obj+obj\FURTKS.obj+obj\FUTVAR.obj,out\dialglo.DLL,out\DIALGLO.MAP,%BC50_DIR%\LIB\cw32mti.lib+%BC50_DIR%\LIB\import32.lib+%WG_LIB%\galgsbl.lib+%WG_LIB%\galme.lib+%WG_LIB%\wgserver.lib,DIALGLO.DEF > out\LINK.RSP
%BC50_DIR%\BIN\TLINK32.EXE @out\LINK.RSP
if errorlevel 1 goto fail
if exist out\DIALGLO.DLL del out\DIALGLO.DLL
ren out\dialglo.DLL DIALGLO.DLL
echo SUCCESS: Built out\DIALGLO.DLL
goto end

:fail
echo ERROR: NT build of DIALGLO.DLL failed.
exit /b 1

:end
