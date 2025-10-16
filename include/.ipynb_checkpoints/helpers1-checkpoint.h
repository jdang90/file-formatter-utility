// Define all helper functions for hw1 in this file
#ifndef HELPERS1_H
#define HELPERS1_H

#include <stdio.h>
#include <ctype.h>

int to_upper(char *str);
int to_lower(char *str);
int to_title(char *str);
int remove_symbols(char *str, const char *symbols);
int word_count(const char *text, const char *targer, int *matches);
int all_words_count(const char *text);
int format_text(FILE *input, FILE *output, int max_width);
void print_stats(int totalChars, int totalLines, int totalWords, int longestLine, int occurrences, int has_word_flag);

#endif
