#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main(int argc, char *argv[])
{
    if (argc > 3)
    {
        fprintf(stderr, "usage: reverse <input> <output>\n");
        return (1);
    }

    if (argc == 3 && strcmp(argv[1], argv[2]) == 0)
    {
        fprintf(stderr, "Input and output file must differ\n");
        exit(1);
    }

    FILE *fptr;
    char *line = NULL;
    size_t buffer_size = 0;
    size_t count = 0;
    int i = 0;

    size_t capacity = 10;
    char **lines = malloc(capacity * sizeof(char *));

    if (lines == NULL)
    {
        fprintf(stderr, "malloc failed\n");
        exit(1);
    }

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

    while (getline(&line, &buffer_size, fptr) != -1)
    {
        if (count == capacity)
        {
            capacity += capacity; // double capacity

            char **tmp = realloc(lines, capacity * sizeof(char *));
            if (tmp == NULL)
            {
                fprintf(stderr, "malloc failed\n");
                return (1);
            }
            lines = tmp;
        }

        lines[count] = strdup(line); // allocate memory for the array copy of file insides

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

    for (i = 0; i < count; i++)
    {
        free(lines[i]);
    }
    free(lines);

    free(line);
    return (0);
}