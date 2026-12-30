// reverse.c – prints the lines of a file in reverse order

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>

// Helper that checks if two paths lead to same file, so they are on the same device (st_dev)
// and have same inode number (st_ino). Returns 1 if files are same, 0 otherwise.

// Source - https://stackoverflow.com/q/72332676
// Posted by Mike, modified by community. See post 'Timeline' for change history
// Retrieved 2026-12-22, License - CC BY-SA 4.0

int isSameFile(const char *input_path, const char *output_path)
{
    struct stat input_info;
    struct stat output_info;

    // stat returns 0 on success. If a file can't be checked (e.g. the output file
    // does not exist yet), they can't be the same file.
    if (stat(input_path, &input_info) != 0)
    {
        return 0;
    }
    if (stat(output_path, &output_info) != 0)
    {
        return 0;
    }

    // same device and inode number equals same file
    if (input_info.st_dev == output_info.st_dev && input_info.st_ino == output_info.st_ino)
    {
        return 1;
    }

    return 0;
}

// Main program

int main(int argc, char *argv[])
{
    // at most two user arguments (input and output), argc also counts the program name
    if (argc > 3)
    {
        fprintf(stderr, "usage: reverse <input> <output>\n");
        return (1);
    }

    // output and input must differ or opening the output with "w" would empty input
    if (argc == 3 && isSameFile(argv[1], argv[2]) == 1)
    {
        fprintf(stderr, "Input and output file must differ\n");
        exit(1);
    }

    FILE *fptr;
    char *line = NULL;      // buffer for one line
    size_t buffer_size = 0; // size of abovementioned buffer
    size_t count = 0;       // number of lines stored
    size_t i = 0;

    // array of pointers to stored lines, capacity doubles if full.
    // https://dev-notes.eu/2019/07/Build-an-Array-of-Strings-From-a-File-in-C/

    size_t capacity = 10;
    char **lines = malloc(capacity * sizeof(char *));

    if (lines == NULL)
    {
        fprintf(stderr, "malloc failed\n");
        exit(1);
    }

    // Read from stdin if no input file given, otherwise open input file
    if (argc == 1)
    {
        fptr = stdin;
    }
    else
    {
        fptr = fopen(argv[1], "r");
        if (fptr == NULL)
        {
            fprintf(stderr, "error: cannot open file '%s'\n", argv[1]);
            exit(1);
        }
    }

    // Read all lines to array
    while (getline(&line, &buffer_size, fptr) != -1)
    {
        if (count == capacity)
        {
            capacity += capacity; // double capacity of array, if full

            // realloc into tmp first, so the old array isn't lost if realloc fails
            char **tmp = realloc(lines, capacity * sizeof(char *));
            if (tmp == NULL)
            {
                fprintf(stderr, "malloc failed\n");
                return (1);
            }
            lines = tmp;
        }

        // copy of line stored because getline reuses the same buffer for each line
        lines[count] = strdup(line);

        if (lines[count] == NULL)
        {
            fprintf(stderr, "malloc failed\n");
            return (1);
        }

        count++;
    }

    if (fptr != stdin)
    {
        fclose(fptr);
    }

    FILE *result_fptr;

    // Write the lines from last to first to the output file if given, otherwise to stdout
    if (argc == 3)
    {
        result_fptr = fopen(argv[2], "w");
        if (result_fptr == NULL)
        {
            fprintf(stderr, "error: cannot open file '%s'\n", argv[2]);
            return (1);
        }

        for (i = count; i > 0; i--)
        {
            fprintf(result_fptr, "%s", lines[i - 1]);

            char *current_line = lines[i - 1];
            size_t line_length = strlen(current_line);

            // if no newline in the last line, newline added so lines are separated
            if (current_line[line_length - 1] != '\n')
            {
                fprintf(result_fptr, "\n");
            }
        }

        fclose(result_fptr);
    }
    else
    {
        for (i = count; i > 0; i--)
        {
            printf("%s", lines[i - 1]);

            char *current_line = lines[i - 1];
            size_t line_length = strlen(current_line);

            if (current_line[line_length - 1] != '\n')
            {
                printf("\n");
            }
        }
    }

    // Free stored lines, array and getline buffer
    for (i = 0; i < count; i++)
    {
        free(lines[i]);
    }
    free(lines);

    free(line);
    return (0);
}