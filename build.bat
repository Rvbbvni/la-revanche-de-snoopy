@echo off
setlocal
echo Compilation de La Revanche de Snoopy...

set "GCC_CMD="
where gcc >nul 2>nul
if %ERRORLEVEL% EQU 0 (
    set "GCC_CMD=gcc"
) else if exist "%LOCALAPPDATA%\Programs\CLion\bin\mingw\bin\gcc.exe" (
    set "PATH=%LOCALAPPDATA%\Programs\CLion\bin\mingw\bin;%PATH%"
    set "GCC_CMD=%LOCALAPPDATA%\Programs\CLion\bin\mingw\bin\gcc.exe"
)

if defined GCC_CMD (
    "%GCC_CMD%" -Wall -Wextra -std=c99 -Iinclude src\main.c src\game.c src\snoopy.c src\ball.c src\level.c src\menu.c src\save.c src\console_utils.c -o snoopy_game.exe
) else (
    where cmake >nul 2>nul
    if %ERRORLEVEL% EQU 0 (
        cmake -B build && cmake --build build
        if %ERRORLEVEL% EQU 0 copy /Y "build\snoopy_game.exe" "snoopy_game.exe" >nul
    ) else (
        echo.
        echo [ERREUR] Aucun compilateur GCC ou CMake trouve dans le PATH.
        exit /b 1
    )
)

if %ERRORLEVEL% EQU 0 (
    echo.
    echo ========================================================
    echo  [SUCCES] Compilation terminee avec succes !
    echo  Executable cree : snoopy_game.exe
    echo ========================================================
) else (
    echo.
    echo [ERREUR] La compilation a echoue. Verifiez les messages d'erreur ci-dessus.
    exit /b 1
)
