# Project 1: Warmup to C and Unix Programming – reverse.c

Prints the lines of a .txt-file in reverse order. Solution to the first practice project in the course CT30A3370 Käyttöjärjestelmät ja systeemiohjelmointi, named Project 1: Warmup to C and Unix Programming. Written in C with only the standard library and `<sys/stat.h>`.

## Requirements (tested with)

- C compiler gcc
- Linux

## Compiling

```
gcc -Wall -Werror -o reverse reverse.c
```

## Usage

Run the commands from repo root. The program can be run three ways:

```
./reverse
./reverse input.txt
./reverse input.txt output.txt
```

With no user given arguments, the program reads lines from standard input until `ctrl + D` and prints them to the standard output. With just the input-file given, it reads the lines to standard output in reversed order from there instead. With both input and output -files given, it writes the lines in reversed order to the output. The output-file is created if it does not exist, and cleared and written on top if it does exist.

[screenshot here]

## Logic

Lines are read with `getline()`, which allocates memory for and grows it's own buffer. Each line is copied into an array of pointers with `strdup()`, so that `getline()` can reuse buffer. The array starts with room for 10 lines and doubles with `realloc()` when it is full. Therefore, the program doesn't have limits for line or file length.

The lines are written from last line to first, so in reverse order. If the last line has no newline, the program adds one, so lines are separated. Memory is freed at the end.

Reference code linked in comments if closely applied.

## Error handling

Errors printed to standard error, in an error sitation the program exits with code 1. Error situations accounted for:

- more than two arguments: `usage: reverse <input> <output>`
- input and output are the same file: `Input and output file must differ`
- file cannot be opened: `error: cannot open file 'name'`
- memory allocations fail: `malloc failed`

## Testing

Besides the usage and error cases above, the program was tested with an empty file and a file that does not end with a newline.
