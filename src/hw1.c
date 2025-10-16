// Justin Dang
// jkdang1

#include "hw1.h"
// You may define any helper functions you want. Place them in helpers.c/.h

// Main program
int main(int argc, char *argv[]) {
    if (argc < 2) {
        fprintf(stderr, "ERROR! %s", USAGE_MSG);
        return 1;
    }
    
    char option = argv[1][1];  // Extract first option (-L, -U, etc.)

        // Handle -h option separately since it goes to stdout not stderr    
    if (option == 'h') {
        printf("%s", USAGE_MSG);
        return 0;
    }
    
    // Validate options
    if (option != 'U' && option != 'L' && option != 'T' && option != 't' && option != 'R') {
        fprintf(stderr, "ERROR! %s", USAGE_MSG);
        return 1;
    }
        
    // Handle -R separately (must have exactly one more argument, or can have -W which is ignored)
    if (option == 'R') {
        if (argc != 3 && argc != 4 && argc != 5) {  // Allow argc=3 (just symbols), argc=4 (symbols + -W), or argc=5 (symbols + -W WORD)
            fprintf(stderr, "ERROR! %s", USAGE_MSG);
            return 1;
        }
    }
    
    // Handle -W logic for other flags (not R) 
    int has_word_flag = 0;
    char *targetWord = NULL;
    if (option != 'R') {
        if (argc == 4 && strcmp(argv[2], "-W") == 0) {
            has_word_flag = 1;
            targetWord = argv[3];
        } else if (argc == 3 && strcmp(argv[2], "-W") == 0){
            // This handles if no word is provided with -W
            fprintf(stderr, "ERROR! %s", USAGE_MSG);
            return 1;
        } else if (argc > 2 && strcmp(argv[2], "-W") != 0) {
            // if user provided another invalid flag
            fprintf(stderr, "ERROR! %s", USAGE_MSG);
            return 1;
        } else if (argc > 4){
            // We need an error message for if there are too many arguments
            fprintf(stderr, "ERROR! %s", USAGE_MSG);
            return 1;
        }
    }
    
    // Variables for stats 
    int totalChars = 0;
    int totalLines = 0;
    int totalWords = 0;
    int longestLine = 0;
    int occurrences = 0;
    int last_char_was_newline = 0;  // Track if last line ended with newline
    
    char *line = NULL;
    size_t bufsize = 0;
    ssize_t line_len;
    
    while ((line_len = getline(&line, &bufsize, stdin)) != -1) {
        int actual_len = line_len;
        if (line_len > 0 && line[line_len - 1] == '\n') {
            actual_len = line_len - 1;
            last_char_was_newline = 1;
        } else{
            last_char_was_newline = 0;
        }
        
        totalLines++;
        totalChars += line_len;
        
        if (actual_len > longestLine)
            longestLine = actual_len;
        
        // Count words before modification due to -R behavior
        totalWords += all_words_count(line);
        if (has_word_flag) {
            word_count(line, targetWord, &occurrences);
        }
        
        // Apply our functions
        if (option == 'U') {
            to_upper(line);
        } else if (option == 'L') {
            to_lower(line);
        } else if (option == 'T') {
            to_title(line);
        } else if (option == 'R') {
            remove_symbols(line, argv[2]);
        } else if (option == 't') {
            // text wrapping 
            int col = 0;
            for (int i = 0; line[i] != '\0'; i++) {
                char c = line[i];
                if (col >= 80 && !isspace((unsigned char)c)) {
                    putchar('\n');
                    if (col > longestLine) longestLine = col;
                    col = 0;
                }
                putchar(c);
                col++;
            }
        }

        // Print formatted output (Don't do for -t because we printed in our implementation)
        if (option != 't') {
            printf("%s", line);
        }
    }
    
    free(line);  // Free dynamically allocated memory
    if (last_char_was_newline) {
        totalLines++;
    }
    // Handle empty file (It should be an error, not a bunch of 0s)
    if (totalLines == 0){
        fprintf(stderr, "ERROR! %s", USAGE_MSG);
        return 1;
    }
    
    fflush(stdout); // Command I found that forces buffered data to be written out. Fixes bug where statistics printed before file for -R and -W

    // Call our print stats function for the statistics!
    print_stats(totalChars, totalLines, totalWords, longestLine, occurrences, has_word_flag);
    
    return 0;
}
