#!/bin/bash
echo "Compilation du projet La Revanche de Snoopy pour Linux / WSL..."
gcc -Wall -Wextra -std=c99 -Iinclude src/main.c src/game.c src/snoopy.c src/ball.c src/level.c src/menu.c src/save.c src/console_utils.c -o snoopy_game
if [ $? -eq 0 ]; then
    chmod +x snoopy_game
    echo ""
    echo "========================================================"
    echo " [SUCCES] Compilation terminee avec succes !"
    echo " Executable cree : ./snoopy_game"
    echo " Lancement avec : ./snoopy_game"
    echo "========================================================"
else
    echo ""
    echo "[ERREUR] La compilation a echoue."
fi
