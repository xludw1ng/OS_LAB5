#include <stdio.h>

int main(int argc, char *argv[])
{
    if (argc != 2) {
        fprintf(stderr, "Usage: %s <output_file>\n", argv[0]);
        return 1;
    }

    FILE *output = fopen(argv[1], "w");
    if (output == NULL) {
        perror("Cannot open the output file");
        return 1;
    }

    int character;
    int status = 0;
    while ((character = fgetc(stdin)) != EOF) {
        if (fputc(character, output) == EOF) {
            perror("Cannot write to output file");
            status = 1;
            break;
        }
    }

    if (ferror(stdin)) {
        perror("Cannot read from keyboard");
        status = 1;
    }
    if (fclose(output) == EOF) {
        perror("Cannot close output file");
        status = 1;
    }
    return status;
}
