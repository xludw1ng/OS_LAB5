#include <stdio.h>
#include <sys/stat.h>

int main(int argc, char *argv[])
{
    if (argc != 3) {
        fputs("Usage: ./copy_file SOURCE DESTINATION\n", stderr);
        return 1;
    }

    struct stat source, destination;
    if (stat(argv[1], &source) == -1) {
        perror("Cannot access source file");
        return 1;
    }
    if (stat(argv[2], &destination) == 0 &&
        source.st_dev == destination.st_dev &&
        source.st_ino == destination.st_ino) {
        fputs("Source and destination are the same file.\n", stderr);
        return 1;
    }

    FILE *input = fopen(argv[1], "r");
    if (input == NULL) {
        perror("Cannot open source file");
        return 1;
    }

    FILE *output = fopen(argv[2], "w");
    if (output == NULL) {
        perror("Cannot open destination file");
        fclose(input);
        return 1;
    }

    int c;
    while ((c = getc(input)) != EOF) {
        if (putc(c, output) == EOF)
            break;
    }

    int failed = c != EOF || ferror(input);
    if (fclose(input) == EOF)
        failed = 1;
    if (fclose(output) == EOF)
        failed = 1;

    if (!failed && chmod(argv[2], source.st_mode & 0777) == -1) {
        perror("Cannot copy permissions");
        return 1;
    }
    if (failed)
        fputs("File read, write, or close error.\n", stderr);
    return failed;
}
