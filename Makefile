CC = gcc
CFLAGS = -Wall -Wextra -std=c99 -Iinclude
SRC = src/main.c src/game.c src/snoopy.c src/ball.c src/level.c src/menu.c src/save.c src/console_utils.c
OBJ = $(SRC:.c=.o)
CORE_OBJ = src/game.o src/snoopy.o src/ball.o src/level.o src/menu.o src/save.o src/console_utils.o

ifeq ($(OS),Windows_NT)
    TARGET = snoopy_game.exe
    TEST_TARGET = test_snoopy.exe
    RM_CMD = del /Q src\*.o $(TARGET) $(TEST_TARGET) 2>nul || exit 0
else
    TARGET = snoopy_game
    TEST_TARGET = test_snoopy
    RM_CMD = rm -f src/*.o $(TARGET) $(TEST_TARGET)
endif

all: $(TARGET)

$(TARGET): $(OBJ)
	$(CC) $(OBJ) -o $(TARGET)

$(TEST_TARGET): tests/test_snoopy.c $(CORE_OBJ)
	$(CC) $(CFLAGS) tests/test_snoopy.c $(CORE_OBJ) -o $(TEST_TARGET)

test: $(TEST_TARGET)
	./$(TEST_TARGET)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	$(RM_CMD)
