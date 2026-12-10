#ifndef UI_H
#define UI_H
#include "game.h"
#include "scores.h"

void ui_init(void);
void ui_menu(void);
void ui_rules(void);
void ui_board(const Game *game);
void ui_keyboard(const Game *game);
void ui_scores(const Scores *scores);
void ui_word(const Word *word);
#endif
