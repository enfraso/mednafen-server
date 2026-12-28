@echo off
title Mednafen Server Web Admin

cd /d "%~dp0"

set "PATH=%~dp0;%PATH%"

echo ========================================
echo       MEDNAFEN SERVER WEB ADMIN
echo ========================================
echo.

mednafen-server.exe standard.conf

echo.
echo Servidor encerrado.
pause
