@echo off
REM Run from the Cygwin installation or adjust this path to your Cygwin bin directory.
REM The Cygwin runtime (cygwin1.dll) must be installed and available.
set CYGWIN_BIN=C:\cygwin64\bin
"%CYGWIN_BIN%\bash.exe" -lc "cd \"$(cygpath -u '%~dp0')\" && ./src/mednafen-server ./standard.conf"
pause
