@echo off
echo Compilation du projet La Revanche de Snoopy...
gcc -Wall -Wextra -std=c99 -Iinclude src\main.c src\game.c src\snoopy.c src\ball.c src\level.c src\menu.c src\save.c src\console_utils.c -o snoopy_game.exe
if %ERRORLEVEL% EQU 0 (
    echo.
    echo ========================================================
    echo  [SUCCES] Compilation terminee avec succes !
    echo  Executable cree : snoopy_game.exe
    echo ========================================================
) else (
    echo.
    echo [ERREUR] La compilation a echoue. Verifiez les messages d'erreur ci-dessus.
)
