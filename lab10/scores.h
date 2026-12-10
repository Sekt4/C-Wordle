#ifndef SCORES_H
#define SCORES_H

typedef struct {
    int played;
    int wins;
    int streak;
    int best;
} Scores;

/* 1 = valid, 0 = missing, -1 = invalid or unreadable. */
int scores_load(Scores *scores, const char *filename);
int scores_save(const Scores *scores, const char *filename);
void scores_update(Scores *scores, int won);
#endif
