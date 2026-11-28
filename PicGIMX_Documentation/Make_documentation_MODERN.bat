@echo off
rem ---------------------------------------------------------------------------
rem  PicGIM documentation - modern skin (Doxygen 1.18)
rem  Use this script instead of Make_documentation_X_overwrite.bat: that one
rem  replaces doxygen.css with the old picgim.css and would undo the modern skin.
rem  The skin is picgim_modern.css, loaded by Doxygen itself (HTML_EXTRA_STYLESHEET).
rem ---------------------------------------------------------------------------
cd /d "%~dp0"

where doxygen >nul 2>&1 || set "PATH=E:\GitHub Asy\Tools portable\Documentazione\doxygen-1.18.0;%PATH%"

rem Graphviz (dot) is needed for the graphs: without it Doxygen skips them silently
if exist "C:\Program Files\Graphviz\bin\dot.exe" set "PATH=%PATH%;C:\Program Files\Graphviz\bin"
for /f "tokens=1" %%v in ('doxygen --version') do set DOXYVER=%%v
echo Doxygen %DOXYVER%

rem Tickets: read the open issues from GitHub (keeps the last file if offline)
powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0gen_tickets.ps1"

if exist html rmdir /S /Q html
doxygen Doxyfile_DEFINE
if errorlevel 1 (
	echo Doxygen failed.
	exit /b 1
)

copy /Y .\*.png  .\html\PicGIM_05 >nul
copy /Y .\*.jpg  .\html\PicGIM_05 >nul
copy /Y .\*.gif  .\html\PicGIM_05 >nul
copy /Y .\*.c    .\html\PicGIM_05 >nul

rem Cards: wrap every section in a card (remove this line to get the plain look)
powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0postprocess_cards.ps1" -HtmlDir "%~dp0html\PicGIM_05"

echo %DOXYVER%> .\html\PicGIM_05\doxygen_version.txt
echo Done: html\PicGIM_05\index.html