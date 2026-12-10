#include "dictionary.h"
#include <stdlib.h>
#include <string.h>

int read_line(FILE *stream, char *buffer, int size) {
    int c, n = 0, invalid = 0, seen = 0;
    while ((c = fgetc(stream)) != EOF && c != '\n') {
        seen = 1;
        if (c == 0 || n >= size - 1) invalid = 1;
        else buffer[n++] = (char)c;
    }
    if (c == EOF && !seen) return 0;
    if (n > 0 && buffer[n - 1] == '\r') n--;
    buffer[n] = '\0';
    return invalid ? -1 : 1;
}

int word_parse(const char *text, Word *word) {
    const unsigned char *p = (const unsigned char *)text;
    word->length = 0;
    while (*p) {
        unsigned int letter;
        if ((p[0] != 0xD0 && p[0] != 0xD1) ||
            (p[1] & 0xC0) != 0x80 || word->length == MAX_LENGTH)
            return 0;
        letter = ((p[0] & 0x1F) << 6) | (p[1] & 0x3F);
        if (letter >= 0x410 && letter <= 0x42F) letter += 32;
        if (letter == 0x401) letter = 0x451; /* Ё -> ё */
        if (!((letter >= 0x430 && letter <= 0x44F) || letter == 0x451))
            return 0;
        word->letters[word->length++] = letter;
        p += 2;
    }
    return word->length >= 4;
}

void word_print_letter(unsigned int letter) {
    putchar((int)(0xC0 | (letter >> 6)));
    putchar((int)(0x80 | (letter & 0x3F)));
}

int word_equal(const Word *a, const Word *b) {
    if (a->length != b->length) return 0;
    for (int i = 0; i < a->length; i++)
        if (a->letters[i] != b->letters[i]) return 0;
    return 1;
}

int dictionary_contains(const Dictionary *dict, const Word *word) {
    for (int i = 0; i < dict->count; i++)
        if (word_equal(&dict->words[i], word)) return 1;
    return 0;
}

int dictionary_load(Dictionary *dict, const char *filename) {
    FILE *f = fopen(filename, "r");
    char line[INPUT_SIZE];
    int result, first = 1;
    dict->count = dict->skipped = 0;
    if (!f) return 0;
    while ((result = read_line(f, line, sizeof(line))) != 0) {
        Word word;
        char *start = line;
        if (first && strncmp(line, "\xEF\xBB\xBF", 3) == 0) start += 3;
        first = 0;
        if (result < 0 || !word_parse(start, &word)) {
            dict->skipped++;
            continue;
        }
        if (dictionary_contains(dict, &word)) continue;
        if (dict->count == MAX_WORDS) {
            dict->skipped++;
            continue;
        }
        dict->words[dict->count++] = word;
    }
    int ok = !ferror(f);
    fclose(f);
    return ok && dict->count > 0;
}

int dictionary_choose(const Dictionary *dict, int length, Word *word) {
    int indexes[MAX_WORDS], count = 0;
    for (int i = 0; i < dict->count; i++)
        if (dict->words[i].length == length) indexes[count++] = i;
    if (count == 0) return 0;
    *word = dict->words[indexes[rand() % count]];
    return 1;
}
