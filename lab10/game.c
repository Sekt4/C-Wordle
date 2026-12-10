#include "game.h"

void game_start(Game *game, Word secret) {
    game->secret = secret;
    game->count = 0;
    game->won = 0;
}

void game_compare(const Word *secret, const Word *guess, LetterState states[]) {
    int used[MAX_LENGTH] = {0};
    /* First mark letters in the correct positions. */
    for (int i = 0; i < secret->length; i++) {
        states[i] = ABSENT;
        if (secret->letters[i] == guess->letters[i]) {
            states[i] = CORRECT;
            used[i] = 1;
        }
    }
    /* Then match the remaining letters, each at most once. */
    for (int i = 0; i < secret->length; i++) {
        if (states[i] == CORRECT) continue;
        for (int j = 0; j < secret->length; j++) {
            if (!used[j] && guess->letters[i] == secret->letters[j]) {
                states[i] = PRESENT;
                used[j] = 1;
                break;
            }
        }
    }
}

void game_add_attempt(Game *game, Word guess) {
    if (game_finished(game) || guess.length != game->secret.length) return;
    Attempt *attempt = &game->attempts[game->count];
    attempt->word = guess;
    game_compare(&game->secret, &guess, attempt->states);
    game->count++;
    game->won = word_equal(&game->secret, &guess);
}

int game_finished(const Game *game) {
    return game->won || game->count == MAX_ATTEMPTS;
}

LetterState game_keyboard_state(const Game *game, unsigned int letter) {
    LetterState best = UNKNOWN;
    for (int i = 0; i < game->count; i++) {
        const Attempt *a = &game->attempts[i];
        for (int j = 0; j < a->word.length; j++) {
            if (a->word.letters[j] == letter && a->states[j] > best)
                best = a->states[j];
        }
    }
    return best;
}
