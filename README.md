# File Formatter Utility (C)
A command-line C program that formats and manipulates text files using user-specified flags for case conversion, symbol replacement, and word counting.  
Built and tested on Linux using GCC, GDB, and Makefiles.


## Testing & Validation
The utility was validated by running multiple command-line scenarios:

formattxt reformats ASCII characters read from standard input (STDIN) and prints the converted input to standard out (STDOUT). Statistics about the input are printed to standard error (STDERR) on successful execution (exit status is 0).

The following statistics based on the input read from STDIN (not the reformatted output) are printed to STDERR in the following order, one value per line without any labels:
- total number of characters
- total number of lines
- total number of **words**. A **word** is defined as any non-zero length sequence of characters delimited by one or more whitespace characters.
- length of the longest line (in characters)
- [only printed when -W is specified] total number of ocurrences of string **WORD** (**WORD** may contain any characters except whitespace).

```bash
# Convert all text to uppercase
./bin/formattxt -U < rsrc/sample1.txt > output_upper.txt

# Replace symbols with custom tokens
./bin/formattxt -R @ -W UCI < rsrc/sample2.txt > output_replaced.txt

# Format and print statistics
./bin/formattxt -t < rsrc/theBIGC.txt

#List of options:
formattxt -h
formattxt -L [-W WORD]
formattxt -U [-W WORD]
formattxt -T [-W WORD]
formattxt -t [-W WORD]
formattxt -R SYMBOLS

