#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "dictionary.h"
#include "game.h"
#include "scores.h"
#include "ui.h"

#define WORDS_FILE "words.txt"
#define SCORES_FILE "scores.txt"

static void play(const Dictionary *dict, Scores *scores) {
    char line[INPUT_SIZE];
    Word secret, guess;
    Game game;
    int length, result;

    while (1) {
        printf("\nДлина слова (4, 5, 6; 0 — назад): ");
        fflush(stdout);
        result = read_line(stdin, line, sizeof(line));
        if (result == 0 || (result == 1 && strcmp(line, "0") == 0)) return;
        if (result == 1 && strlen(line) == 1 && line[0] >= '4' && line[0] <= '6') {
            length = line[0] - '0';
            if (dictionary_choose(dict, length, &secret)) break;
            puts("В словаре нет слов этой длины.");
        } else puts("Введите 4, 5, 6 или 0.");
    }
    game_start(&game, secret);
    ui_board(&game);
    ui_keyboard(&game);
    while (!game_finished(&game)) {
        printf("\nПопытка %d/%d (0 — назад): ", game.count + 1, MAX_ATTEMPTS);
        fflush(stdout);
        result = read_line(stdin, line, sizeof(line));
        if (result == 0 || (result == 1 && strcmp(line, "0") == 0)) {
            puts("Игра прервана. Статистика не изменена.");
            return;
        }
        if (result < 0 || !word_parse(line, &guess) || guess.length != length) {
            printf("Ошибка: введите ровно %d русских букв.\n", length);
            continue;
        }
        if (!dictionary_contains(dict, &guess)) {
            puts("Такого слова нет в словаре.");
            continue;
        }
        game_add_attempt(&game, guess);
        ui_board(&game);
        ui_keyboard(&game);
    }
    if (game.won) printf("\nСлово угадано. Использовано попыток: %d.\n", game.count);
    else {
        printf("\nПопытки закончились. Загаданное слово: ");
        ui_word(&game.secret);
        putchar('\n');
    }
    scores_update(scores, game.won);
    if (!scores_save(scores, SCORES_FILE))
        puts("Ошибка: не удалось сохранить статистику в scores.txt.");
    ui_scores(scores);
}

int main(void) {
    Dictionary dict;
    Scores scores;
    char line[INPUT_SIZE];
    ui_init();
    srand((unsigned int)time(NULL));
    if (!dictionary_load(&dict, WORDS_FILE)) {
        puts("Ошибка: words.txt не открывается, пуст или не содержит подходящих слов.");
        return 1;
    }
    if (dict.skipped) printf("Пропущено некорректных/лишних строк: %d\n", dict.skipped);
    if (scores_load(&scores, SCORES_FILE) < 0)
        puts("Внимание: scores.txt повреждён или недоступен. Статистика начата с нуля; после игры файл будет перезаписан, если доступен.");
    while (1) {
        ui_menu();
        int result = read_line(stdin, line, sizeof(line));
        if (result == 0 || (result == 1 && strcmp(line, "0") == 0)) break;
        if (result < 0) { puts("Некорректный ввод."); continue; }
        if (strcmp(line, "1") == 0) play(&dict, &scores);
        else if (strcmp(line, "2") == 0) ui_scores(&scores);
        else if (strcmp(line, "3") == 0) ui_rules();
        else puts("Некорректный пункт меню. Попробуйте ещё раз.");
    }
    puts("So long!");
    return 0;
}
