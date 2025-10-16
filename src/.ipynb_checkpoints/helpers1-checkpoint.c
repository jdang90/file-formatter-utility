// Implement all helper functions for hw1 in this file
#include "helpers1.h"
#include <string.h>
#include <stdlib.h>

int to_upper(char *str){
    for (int i = 0; str[i] != '\0'; i++){
        str[i] = toupper((unsigned char)str[i]);
    }
    return 0;
}

int to_lower(char *str){
    for (int i = 0; str[i] != '\0'; i++){
        str[i] = tolower((unsigned char)str[i]);
    }
    return 0;
}

int to_title(char *str){
    int start_of_word = 1;
    for (int i = 0; str[i] != '\0'; i++){
        if (start_of_word && isalpha((unsigned char)str[i])){
            str[i] = toupper((unsigned char)str[i]);
            start_of_word = 0;
        } else if (isalpha((unsigned char)str[i])){
            str[i] = tolower((unsigned char)str[i]);
        } else {
            start_of_word = 1;
        }
    }
    return 0;
}

int remove_symbols(char *str, const char *symbols){
    int src = 0, dst = 0;  // src is the index for original string. dst is index for our "cleaned" string

    while (str[src] != '\0'){
        // Check if the current char is the symbol to remove
        if (strchr(symbols, str[src]) == NULL){ 
            str[dst++] = str[src]; // Keep it since not found
        }
        src++; //skip otherwise
    }

    str[dst] = '\0'; // Remember to null terminate
    return 0;
}

int word_count(const char *text, const char *target, int *matches){
    char current[256]; // This is our word buffer
    int idx = 0;
    for (int i = 0; ; i++){
        char c = text[i];
        // Conditions for word: whitespace or end of file/line(which is treated as whitespace)
        // Example. California is a different word from California.
        if (c == '\0' || isspace((unsigned char)c)) {
            if (idx > 0) {  // Finished a word
                current[idx] = '\0';
                if (strcmp(current, target) == 0) {
                    (*matches)++;
                }
            }
            idx = 0; // reset for next word
            if (c == '\0')
                break;
        } else {
            if (idx < 255){
                current[idx++] = c;
            } 
        }
    }
    return 0;
}

int all_words_count(const char *text) {
    int words = 0;
    int in_word = 0;

    for (size_t i = 0; ; i++) {
        unsigned char c = (unsigned char)text[i];

        if (c == '\0') {
            if (in_word) words++; // last word before EOF
            break;
        }

        if (isspace(c)) {
            if (in_word) {
                words++;
                in_word = 0;
            }
        } else {
            in_word = 1;
        }
    }

    return words;
}

int format_text(FILE *input, FILE *output, int max_width){
    char *line = NULL;
    size_t bufsize = 0;
    ssize_t line_len;
    int line_length = 0;
    
    while ((line_len = getline(&line, &bufsize, input)) != -1) {
        // Tokenize this line
        char *token = strtok(line, " \t\n");
        while (token != NULL) {
            int word_len = strlen(token);
            
            // If this word doesn't fit, start new line
            if (line_length > 0 && line_length + word_len + 1 > max_width) {
                fprintf(output, "\n");
                line_length = 0;
            }
            
            // Print space only if not at start of line
            if (line_length > 0) {
                fprintf(output, " ");
                line_length++;
            }
            
            // Print the word
            fprintf(output, "%s", token);
            line_length += word_len;
            
            token = strtok(NULL, " \t\n");
        }
    }
    
    fprintf(output, "\n"); // final newline
    free(line);
    return 0;
}

void print_stats(int totalChars, int totalLines, int totalWords, 
                 int longestLine, int occurrences, int has_word_flag) {
    if (has_word_flag)
        fprintf(stderr, "%-d\n%-d\n%-d\n%-d\n%-d\n",
                totalChars, totalLines, totalWords, longestLine, occurrences);
    else
        fprintf(stderr, "%-d\n%-d\n%-d\n%-d\n",
                totalChars, totalLines, totalWords, longestLine);
}