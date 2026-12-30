@echo off
rem Native DOS build script for fu-globals (DIALGLO.DLL)
rem No Python required. Override tool paths via environment variables:
rem   set BC_DIR=C:\BC31
rem   set WG_INC=C:\WGSDEV\INC
rem   set WG_LIB=C:\WGSDEV\LIB
rem   set PHAR_DIR=C:\PHARLAP

if "%BC_DIR%"=="" set BC_DIR=C:\BC31
if "%WG_INC%"=="" set WG_INC=C:\WGSDEV\INC
if "%WG_LIB%"=="" set WG_LIB=C:\WGSDEV\LIB
if "%PHAR_DIR%"=="" set PHAR_DIR=C:\PHARLAP

if not exist obj mkdir obj
if not exist out mkdir out

echo Building DOS target DIALGLO.DLL using %BC_DIR%\BIN\BCC.EXE ...
%BC_DIR%\BIN\BCC.EXE -2 -P-c -d -mh! -h -Tt -O -DTSC_C -DPHARLAP -K -c -O -Ob -Oe -Os -k- -Ol -Op -weas -wpin -wamb -wamp -wdef -wnod -w-pro -wstv -wuse -wcln -wsig -wucp -g255 -j255 -IW:\;S:\;Q:\;B:\INCLUDE -I..\src -I%WG_INC% -I%BC_DIR%\INCLUDE -I%PHAR_DIR%\INC -nobj ..\src\DIALGLO.C
if errorlevel 1 goto fail
%BC_DIR%\BIN\BCC.EXE -2 -P-c -d -mh! -h -Tt -O -DTSC_C -DPHARLAP -K -c -O -Ob -Oe -Os -k- -Ol -Op -weas -wpin -wamb -wamp -wdef -wnod -w-pro -wstv -wuse -wcln -wsig -wucp -g255 -j255 -IW:\;S:\;Q:\;B:\INCLUDE -I..\src -I%WG_INC% -I%BC_DIR%\INCLUDE -I%PHAR_DIR%\INC -nobj ..\src\FUEDIT.C
if errorlevel 1 goto fail
%BC_DIR%\BIN\BCC.EXE -2 -P-c -d -mh! -h -Tt -O -DTSC_C -DPHARLAP -K -c -O -Ob -Oe -Os -k- -Ol -Op -weas -wpin -wamb -wamp -wdef -wnod -w-pro -wstv -wuse -wcln -wsig -wucp -g255 -j255 -IW:\;S:\;Q:\;B:\INCLUDE -I..\src -I%WG_INC% -I%BC_DIR%\INCLUDE -I%PHAR_DIR%\INC -nobj ..\src\FUGRAM.C
if errorlevel 1 goto fail
%BC_DIR%\BIN\BCC.EXE -2 -P-c -d -mh! -h -Tt -O -DTSC_C -DPHARLAP -K -c -O -Ob -Oe -Os -k- -Ol -Op -weas -wpin -wamb -wamp -wdef -wnod -w-pro -wstv -wuse -wcln -wsig -wucp -g255 -j255 -IW:\;S:\;Q:\;B:\INCLUDE -I..\src -I%WG_INC% -I%BC_DIR%\INCLUDE -I%PHAR_DIR%\INC -nobj ..\src\FURTKS.C
if errorlevel 1 goto fail
%BC_DIR%\BIN\BCC.EXE -2 -P-c -d -mh! -h -Tt -O -DTSC_C -DPHARLAP -K -c -O -Ob -Oe -Os -k- -Ol -Op -weas -wpin -wamb -wamp -wdef -wnod -w-pro -wstv -wuse -wcln -wsig -wucp -g255 -j255 -IW:\;S:\;Q:\;B:\INCLUDE -I..\src -I%WG_INC% -I%BC_DIR%\INCLUDE -I%PHAR_DIR%\INC -nobj ..\src\FUTVAR.C
if errorlevel 1 goto fail

%BC_DIR%\BIN\TLINK.EXE /Tw /c /C /m /n obj\DIALGLO.obj + obj\FUEDIT.obj + obj\FUGRAM.obj + obj\FURTKS.obj + obj\FUTVAR.obj, out\DIALGLO.DLL, out\DIALGLO.map, %WG_LIB%\wgserver.lib %WG_LIB%\galgsbl.lib %BC_DIR%\LIB\cl.lib, ..\src\DIALGLO.DEF
if errorlevel 1 goto fail
echo SUCCESS: Built out\DIALGLO.DLL
goto end

:fail
echo ERROR: DOS build of DIALGLO.DLL failed.
exit /b 1

:end
