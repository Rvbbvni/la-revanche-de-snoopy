/**
 * @file console_utils.c
 * @brief Implementation multiplateforme (Windows & Linux/WSL/macOS) de la console.
 */

#ifndef _WIN32
    #define _DEFAULT_SOURCE
    #define _POSIX_C_SOURCE 200809L
#endif

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "../include/console_utils.h"
#include "../include/constants.h"

#ifdef _WIN32
    #include <windows.h>
    #include <conio.h>

    void console_init(void) {
        SetConsoleTitle("La revanche de Snoopy - ECE ING3");
        SetConsoleOutputCP(850);
        SetConsoleCP(850);
        console_hide_cursor();
    }

    void console_clear(void) {
        system("cls");
    }

    void console_set_cursor(int x, int y) {
        COORD coord;
        coord.X = (SHORT)x;
        coord.Y = (SHORT)y;
        SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
    }

    void console_hide_cursor(void) {
        HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
        CONSOLE_CURSOR_INFO cursorInfo;
        GetConsoleCursorInfo(hConsole, &cursorInfo);
        cursorInfo.bVisible = FALSE;
        SetConsoleCursorInfo(hConsole, &cursorInfo);
    }

    static void console_show_cursor(void) {
        HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
        CONSOLE_CURSOR_INFO cursorInfo;
        GetConsoleCursorInfo(hConsole, &cursorInfo);
        cursorInfo.bVisible = TRUE;
        SetConsoleCursorInfo(hConsole, &cursorInfo);
    }

    void console_set_color(int textColor, int bgColor) {
        HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
        WORD attribute = (WORD)((bgColor << 4) | (textColor & 0x0F));
        SetConsoleTextAttribute(hConsole, attribute);
    }

    void console_reset_color(void) {
        console_set_color(COLOR_LIGHTGRAY, COLOR_BLACK);
    }

    int console_key_pressed(void) {
        return _kbhit();
    }

    int console_get_key(void) {
        int key = _getch();
        if (key == 0 || key == 224) {
            /* Les codes scan Windows ne doivent pas etre confondus avec ASCII:
             * 80 est aussi 'P' (pause), et 75 est aussi 'K' (sauvegarde). */
            switch (_getch()) {
                case 72: return KEY_UP_ARROW;
                case 80: return KEY_DOWN_ARROW;
                case 75: return KEY_LEFT_ARROW;
                case 77: return KEY_RIGHT_ARROW;
                default: return 0;
            }
        }
        return key;
    }

    void console_flush_input(void) {
        while (_kbhit()) {
            (void)_getch();
        }
    }

    int console_read_line(char *buffer, int maxLen) {
        if (!buffer || maxLen <= 1) return 0;

        console_flush_input();
        console_show_cursor();
        fflush(stdout);

        if (!fgets(buffer, maxLen, stdin)) {
            buffer[0] = '\0';
            console_hide_cursor();
            return 0;
        }

        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[--len] = '\0';
        } else {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
        }
        while (len > 0 && (buffer[len - 1] == '\r' || buffer[len - 1] == ' ' || buffer[len - 1] == '\t')) {
            buffer[--len] = '\0';
        }

        size_t start = 0;
        while (buffer[start] == ' ' || buffer[start] == '\t') {
            start++;
        }
        if (start > 0) {
            memmove(buffer, buffer + start, len - start + 1);
            len -= start;
        }

        console_hide_cursor();
        return len > 0;
    }

    void console_sleep(int ms) {
        Sleep((DWORD)ms);
    }

    long long console_get_time_ms(void) {
        static LARGE_INTEGER frequency;
        static int frequencyInitialized = 0;
        LARGE_INTEGER counter;

        if (!frequencyInitialized) {
            if (!QueryPerformanceFrequency(&frequency) || frequency.QuadPart <= 0) {
                return (long long)GetTickCount();
            }
            frequencyInitialized = 1;
        }

        if (!QueryPerformanceCounter(&counter)) {
            return (long long)GetTickCount();
        }

        return (counter.QuadPart / frequency.QuadPart) * 1000LL +
               (counter.QuadPart % frequency.QuadPart) * 1000LL / frequency.QuadPart;
    }

#else
    /* ===================================================================== */
    /*                         IMPLEMENTATION POSIX / LINUX / WSL            */
    /* ===================================================================== */
    #include <unistd.h>
    #include <termios.h>
    #include <time.h>
    #include <sys/select.h>
    #include <sys/time.h>

    static struct termios original_termios;
    static struct termios raw_termios;
    static int termios_saved = 0;

    static void restore_terminal_mode(void) {
        if (termios_saved) {
            tcsetattr(STDIN_FILENO, TCSANOW, &original_termios);
            printf("\033[?25h\033[0m"); /* Restaurer le curseur et les couleurs */
            fflush(stdout);
        }
    }

    void console_init(void) {
        if (!termios_saved) {
            tcgetattr(STDIN_FILENO, &original_termios);
            termios_saved = 1;
            atexit(restore_terminal_mode);
        }

        raw_termios = original_termios;
        /* Mode raw : desactiver echo et mode canonique (lecture sans Enter) */
        raw_termios.c_lflag &= ~(ECHO | ICANON);
        raw_termios.c_cc[VMIN] = 0;
        raw_termios.c_cc[VTIME] = 0;
        tcsetattr(STDIN_FILENO, TCSANOW, &raw_termios);

        printf("\033]0;La revanche de Snoopy - ECE ING3\007"); /* Titre */
        console_hide_cursor();
        fflush(stdout);
    }

    void console_clear(void) {
        printf("\033[2J\033[H");
        fflush(stdout);
    }

    void console_set_cursor(int x, int y) {
        /* En ANSI, les coordonnees sont 1-basees: ligne (y+1), colonne (x+1) */
        printf("\033[%d;%dH", y + 1, x + 1);
        fflush(stdout);
    }

    void console_hide_cursor(void) {
        printf("\033[?25l");
        fflush(stdout);
    }

    void console_set_color(int textColor, int bgColor) {
        /* Conversion des codes 0-15 en codes ANSI */
        int ansiFg = 37;
        switch (textColor) {
            case COLOR_BLACK:        ansiFg = 30; break;
            case COLOR_BLUE:         ansiFg = 34; break;
            case COLOR_GREEN:        ansiFg = 32; break;
            case COLOR_CYAN:         ansiFg = 36; break;
            case COLOR_RED:          ansiFg = 31; break;
            case COLOR_MAGENTA:      ansiFg = 35; break;
            case COLOR_BROWN:        ansiFg = 33; break;
            case COLOR_LIGHTGRAY:    ansiFg = 37; break;
            case COLOR_DARKGRAY:     ansiFg = 90; break;
            case COLOR_LIGHTBLUE:    ansiFg = 94; break;
            case COLOR_LIGHTGREEN:   ansiFg = 92; break;
            case COLOR_LIGHTCYAN:    ansiFg = 96; break;
            case COLOR_LIGHTRED:     ansiFg = 91; break;
            case COLOR_LIGHTMAGENTA: ansiFg = 95; break;
            case COLOR_YELLOW:       ansiFg = 93; break;
            case COLOR_WHITE:        ansiFg = 97; break;
            default:                 ansiFg = 37; break;
        }

        int ansiBg = 40;
        switch (bgColor) {
            case COLOR_BLACK:        ansiBg = 40; break;
            case COLOR_BLUE:         ansiBg = 44; break;
            case COLOR_GREEN:        ansiBg = 42; break;
            case COLOR_CYAN:         ansiBg = 46; break;
            case COLOR_RED:          ansiBg = 41; break;
            case COLOR_MAGENTA:      ansiBg = 45; break;
            case COLOR_BROWN:        ansiBg = 43; break;
            case COLOR_LIGHTGRAY:    ansiBg = 47; break;
            default:                 ansiBg = 40; break;
        }

        printf("\033[%d;%dm", ansiFg, ansiBg);
        fflush(stdout);
    }

    void console_reset_color(void) {
        printf("\033[0m");
        fflush(stdout);
    }

    int console_key_pressed(void) {
        fd_set readfds;
        FD_ZERO(&readfds);
        FD_SET(STDIN_FILENO, &readfds);

        struct timeval timeout;
        timeout.tv_sec = 0;
        timeout.tv_usec = 0;

        return (select(STDIN_FILENO + 1, &readfds, NULL, NULL, &timeout) > 0);
    }

    static int read_stdin_byte(unsigned char *byte, long timeoutMicroseconds) {
        fd_set readfds;
        FD_ZERO(&readfds);
        FD_SET(STDIN_FILENO, &readfds);

        struct timeval timeout;
        timeout.tv_sec = timeoutMicroseconds / 1000000L;
        timeout.tv_usec = timeoutMicroseconds % 1000000L;

        if (select(STDIN_FILENO + 1, &readfds, NULL, NULL, &timeout) <= 0) {
            return 0;
        }

        return read(STDIN_FILENO, byte, 1) == 1;
    }

    int console_get_key(void) {
        /* Attendre de maniere bloquante qu'une touche soit disponible (comme _getch) */
        while (!console_key_pressed()) {
            console_sleep(10);
        }

        unsigned char ch = 0;
        if (read(STDIN_FILENO, &ch, 1) <= 0) {
            return 0;
        }

        /* Gestion des sequences d'echappement ANSI pour les touches flechees */
        if (ch == 27) { /* Touche ESC */
            /* Regarder s'il y a des octets suivants sans bloquer trop longtemps */
            unsigned char sequenceStart = 0;
            if (read_stdin_byte(&sequenceStart, 50000L)) { /* 50ms */
                if (sequenceStart == '[' || sequenceStart == 'O') {
                    /* CSI peut inclure des parametres (ex. ESC [ 1 ; 5 A).
                     * On lit jusqu'au caractere final et on ignore les
                     * variantes de repetition/modificateur du terminal. */
                    unsigned char finalByte = 0;
                    int bytesRead = 0;
                    int sequenceLength = 0;

                    do {
                        bytesRead = read_stdin_byte(&finalByte, 50000L);
                        sequenceLength++;
                    } while (bytesRead && sequenceLength < 16 &&
                             (finalByte < 0x40 || finalByte > 0x7E));

                    if (bytesRead) {
                        switch (finalByte) {
                            case 'A': return KEY_UP_ARROW;
                            case 'B': return KEY_DOWN_ARROW;
                            case 'C': return KEY_RIGHT_ARROW;
                            case 'D': return KEY_LEFT_ARROW;
                            default: return 0;
                        }
                    }

                    return 0;
                }
            }
            return 27; /* Simple touche Echap */
        }

        return (int)ch;
    }

    void console_flush_input(void) {
        if (termios_saved) {
            tcflush(STDIN_FILENO, TCIFLUSH);
        } else {
            unsigned char dump;
            while (console_key_pressed() && read(STDIN_FILENO, &dump, 1) == 1) {}
        }
    }

    int console_read_line(char *buffer, int maxLen) {
        if (!buffer || maxLen <= 1) return 0;

        console_flush_input();
        if (termios_saved) {
            tcsetattr(STDIN_FILENO, TCSANOW, &original_termios);
        }
        printf("\033[?25h");
        fflush(stdout);

        if (!fgets(buffer, maxLen, stdin)) {
            buffer[0] = '\0';
            if (termios_saved) {
                tcsetattr(STDIN_FILENO, TCSANOW, &raw_termios);
            }
            console_hide_cursor();
            return 0;
        }

        size_t len = strlen(buffer);
        if (len > 0 && buffer[len - 1] == '\n') {
            buffer[--len] = '\0';
        } else {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
        }
        while (len > 0 && (buffer[len - 1] == '\r' || buffer[len - 1] == ' ' || buffer[len - 1] == '\t')) {
            buffer[--len] = '\0';
        }

        size_t start = 0;
        while (buffer[start] == ' ' || buffer[start] == '\t') {
            start++;
        }
        if (start > 0) {
            memmove(buffer, buffer + start, len - start + 1);
            len -= start;
        }

        if (termios_saved) {
            tcsetattr(STDIN_FILENO, TCSANOW, &raw_termios);
        }
        console_hide_cursor();
        return len > 0;
    }

    void console_sleep(int ms) {
        struct timespec ts;
        ts.tv_sec = ms / 1000;
        ts.tv_nsec = (long)(ms % 1000) * 1000000L;
        nanosleep(&ts, NULL);
    }

    long long console_get_time_ms(void) {
        struct timespec now;
        if (clock_gettime(CLOCK_MONOTONIC, &now) == 0) {
            return (long long)now.tv_sec * 1000LL + now.tv_nsec / 1000000LL;
        }

        /* Fallback for systems without a working monotonic clock. */
        struct timeval fallback = {0, 0};
        if (gettimeofday(&fallback, NULL) != 0) return 0;
        return (long long)fallback.tv_sec * 1000LL + fallback.tv_usec / 1000LL;
    }

#endif
