@echo off
setlocal
set "PROJ_ROOT=%~dp0"
set "OT_VER="
for /f "delims=" %%v in ('python -c "import json,pathlib; p=pathlib.Path(r'%PROJ_ROOT%.ot\config.json'); print(json.loads(p.read_text()).get('system',{}).get('toolVersion','') if p.is_file() else '')" 2^>nul') do set "OT_VER=%%v"
if defined OT_VER (
    if exist "%PROJ_ROOT%.ot\bin\%OT_VER%\ot.zipapp" (
        python "%PROJ_ROOT%.ot\bin\%OT_VER%\ot.zipapp" %*
        exit /b
    )
    rem The global launcher downloads and runs the configured version, or fails clearly.
    where ot >nul 2>nul
    if errorlevel 1 (
        echo Error: Open Tasks v%OT_VER% is not installed in .ot\bin\%OT_VER%\ and no global 'ot' launcher was found to download it. 1>&2
        exit /b 1
    )
    ot -C "%PROJ_ROOT%." %*
    exit /b
)
set "BIN=%PROJ_ROOT%.ot\bin\ot.zipapp"
if exist "%BIN%" (
    python "%BIN%" %*
) else (
    ot %*
)
exit /b %ERRORLEVEL%
