# File Formatter Utility (C)
A command-line C program that formats and manipulates text files using user-specified flags for case conversion, symbol replacement, and word counting.  
Built and tested on Linux using GCC, GDB, and Makefiles.


## Testing & Validation
The utility was validated by running multiple command-line scenarios:

```bash
# Convert all text to uppercase
./bin/formattxt -U < rsrc/sample1.txt > output_upper.txt

# Replace symbols with custom tokens
./bin/formattxt -R @ -W UCI < rsrc/sample2.txt > output_replaced.txt

# Format and print statistics
./bin/formattxt -t < rsrc/theBIGC.txt
