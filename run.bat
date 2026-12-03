@echo off
set "PATH=C:\msys64\ucrt64\bin;%PATH%"
set "QT_QPA_PLATFORM_PLUGIN_PATH=C:\msys64\ucrt64\share\qt6\plugins"
cd /d "%~dp0"
"%~dp0build-win\RachaCuca.exe" %*
