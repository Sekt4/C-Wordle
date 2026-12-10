#include "scores.h"
#include "dictionary.h"
#include <stdio.h>
#include <stdlib.h>
#include <errno.h>
#include <limits.h>
#include <ctype.h>

int scores_load(Scores *scores, const char *filename) {
    *scores = (Scores){0, 0, 0, 0};
    FILE *f = fopen(filename, "r");
    if (!f) return errno == ENOENT ? 0 : -1;
    char line[INPUT_SIZE], extra[INPUT_SIZE];
    int result = read_line(f, line, sizeof(line));
    int rest = read_line(f, extra, sizeof(extra));
    int ok = !ferror(f);
    fclose(f);
    if (result != 1 || rest != 0 || !ok) return -1;
    int values[4];
    char *p = line;
    for (int i = 0; i < 4; i++) {
        char *end;
        while (isspace((unsigned char)*p)) p++;
        if (!isdigit((unsigned char)*p)) return -1;
        errno = 0;
        long value = strtol(p, &end, 10);
        if (errno == ERANGE || value > INT_MAX || value < 0) return -1;
        if (*end && !isspace((unsigned char)*end)) return -1;
        values[i] = (int)value;
        p = end;
    }
    while (isspace((unsigned char)*p)) p++;
    if (*p || values[1] > values[0] || values[2] > values[3] ||
        values[3] > values[1] || (values[1] > 0 && values[3] == 0) ||
        (values[0] == values[1] && values[2] != values[1])) return -1;
    *scores = (Scores){values[0], values[1], values[2], values[3]};
    return 1;
}

int scores_save(const Scores *scores, const char *filename) {
    FILE *f = fopen(filename, "w");
    if (!f) return 0;
    int ok = fprintf(f, "%d %d %d %d\n", scores->played, scores->wins,
                     scores->streak, scores->best) >= 0;
    if (fclose(f) != 0) ok = 0;
    return ok;
}

void scores_update(Scores *scores, int won) {
    if (scores->played == INT_MAX) return;
    scores->played++;
    if (won) {
        scores->wins++;
        scores->streak++;
        if (scores->streak > scores->best) scores->best = scores->streak;
    } else {
        scores->streak = 0;
    }
}
