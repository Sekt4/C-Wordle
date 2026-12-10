#include "ui.h"
#include <stdio.h>
#include <stdlib.h>
#ifdef _WIN32
#include <windows.h>
#else
#include <unistd.h>
#endif

static int colors = 0;

void ui_init(void) {
#ifdef _WIN32
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    HANDLE h = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode;
    if (GetConsoleMode(h, &mode) &&
        SetConsoleMode(h, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING)) colors = 1;
#else
    colors = isatty(STDOUT_FILENO);
#endif
    if (getenv("NO_COLOR")) colors = 0;
}

static void cell(unsigned int letter, LetterState state) {
    if (colors) {
        if (state == CORRECT) printf("\033[42;30m");
        else if (state == PRESENT) printf("\033[43;30m");
        else if (state == ABSENT) printf("\033[100;97m");
    }
    printf("[");
    word_print_letter(letter);
    /* Symbols also distinguish states without terminal colors. */
    printf("%c]", state == CORRECT ? '+' : state == PRESENT ? '?' :
                   state == ABSENT ? '-' : ' ');
    if (colors) printf("\033[0m");
}

void ui_menu(void) {
    puts("\n====================================");
    puts("           W O R D L E");
    puts("====================================");
    puts("  1. Новая игра");
    puts("  2. Статистика");
    puts("  3. Правила");
    puts("  0. Выход");
    puts("====================================");
    printf("Ваш выбор: ");
    fflush(stdout);
}

void ui_rules(void) {
    puts("\nПРАВИЛА");
    puts("Угадайте русское слово из 4, 5 или 6 букв за 6 попыток.");
    puts("Вводите только слова из словаря words.txt.");
    puts("[а+] — буква на своём месте (зелёный).");
    puts("[а?] — буква есть, но не на своём месте (жёлтый).");
    puts("[а-] — для этой буквы нет свободного совпадения (серый).");
    puts("Ошибочный ввод не расходует попытку. 0 — вернуться в меню.");
    puts("Незавершённая игра не учитывается в статистике.");
}

void ui_board(const Game *game) {
    printf("\n---------- ПОЛЕ ИГРЫ ----------\n");
    for (int i = 0; i < MAX_ATTEMPTS; i++) {
        printf("%d. ", i + 1);
        for (int j = 0; j < game->secret.length; j++) {
            if (i < game->count)
                cell(game->attempts[i].word.letters[j], game->attempts[i].states[j]);
            else printf("[  ]");
        }
        putchar('\n');
    }
    puts("+ на месте  |  ? есть  |  - нет совпадения");
    printf("Попыток осталось: %d\n", MAX_ATTEMPTS - game->count);
}

static void keyboard_row(const Game *game, const char *letters) {
    const unsigned char *p = (const unsigned char *)letters;
    while (*p) {
        unsigned int letter = ((p[0] & 0x1F) << 6) | (p[1] & 0x3F);
        cell(letter, game_keyboard_state(game, letter));
        p += 2;
    }
    putchar('\n');
}

void ui_keyboard(const Game *game) {
    puts("\nКлавиатура:");
    keyboard_row(game, "ёйцукенгшщзхъ");
    keyboard_row(game, "фывапролджэ");
    keyboard_row(game, "ячсмитьбю");
}

void ui_scores(const Scores *scores) {
    double percent = scores->played ? 100.0 * scores->wins / scores->played : 0;
    puts("\n========== СТАТИСТИКА ==========");
    printf("Сыграно:         %d\n", scores->played);
    printf("Победы:          %d\n", scores->wins);
    printf("Поражения:       %d\n", scores->played - scores->wins);
    printf("Процент побед:   %.1f%%\n", percent);
    printf("Текущая серия:   %d\n", scores->streak);
    printf("Лучшая серия:    %d\n", scores->best);
    puts("================================");
}

void ui_word(const Word *word) {
    for (int i = 0; i < word->length; i++) word_print_letter(word->letters[i]);
}
