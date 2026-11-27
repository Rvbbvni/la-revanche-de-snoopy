CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -Iinclude
SRC = src/main.c src/game.c src/snoopy.c src/ball.c src/level.c src/menu.c src/save.c src/console_utils.c
OBJ = $(SRC:.c=.o)

ifeq ($(OS),Windows_NT)
    TARGET = snoopy_game.exe
    RM_CMD = del /Q src\*.o $(TARGET) 2>nul || exit 0
else
    TARGET = snoopy_game
    RM_CMD = rm -f src/*.o $(TARGET)
endif

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $(TARGET)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(RM_CMD)
