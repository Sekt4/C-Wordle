#ifndef DICTIONARY_H
#define DICTIONARY_H

#include <stdio.h>

#define MAX_LENGTH 6
#define MAX_WORDS 1000
#define INPUT_SIZE 256

typedef struct {
    unsigned int letters[MAX_LENGTH];
    int length;
} Word;

typedef struct {
    Word words[MAX_WORDS];
    int count;
    int skipped;
} Dictionary;

int word_parse(const char *text, Word *word);
void word_print_letter(unsigned int letter);
int word_equal(const Word *a, const Word *b);
int dictionary_load(Dictionary *dict, const char *filename);
int dictionary_contains(const Dictionary *dict, const Word *word);
int dictionary_choose(const Dictionary *dict, int length, Word *word);
/* 1 = line read, 0 = EOF, -1 = line too long or contains NUL. */
int read_line(FILE *stream, char *buffer, int size);

#endif
