#ifndef GAME_H
#define GAME_H
#include "dictionary.h"
#define MAX_ATTEMPTS 6

typedef enum { UNKNOWN, ABSENT, PRESENT, CORRECT } LetterState;

typedef struct {
    Word word;
    LetterState states[MAX_LENGTH];
} Attempt;

typedef struct {
    Word secret;
    Attempt attempts[MAX_ATTEMPTS];
    int count;
    int won;
} Game;

void game_start(Game *game, Word secret);
void game_compare(const Word *secret, const Word *guess, LetterState states[]);
void game_add_attempt(Game *game, Word guess);
int game_finished(const Game *game);
LetterState game_keyboard_state(const Game *game, unsigned int letter);
#endif
