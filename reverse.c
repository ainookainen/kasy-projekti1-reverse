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

    FILE *fptr;
    char *line = NULL;
    size_t len = 0;
    size_t count = 0;
    int i = 0;

    size_t capacity = 10;
    char **lines = malloc(capacity * sizeof(char *));

    if (lines == NULL)
    {
        fprintf(stderr, "malloc failed\n");
        exit(1);
    }

    fptr = fopen(argv[1], "r");
    if (fptr == NULL)
    {
        fprintf(stderr, "error: cannot open file '%s'\n", argv[1]);
        return (1);
    }

    while (getline(&line, &len, fptr) != -1)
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

    for (i = count; i > 0; i--)
    {
        printf("%s", lines[i - 1]);
    }

    free(line);
    fclose(fptr);
    return (0);
}