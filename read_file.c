#define _DEFAULT_SOURCE
#include <errno.h>
#include <stdio.h>
#include <stdlib.h>
#include <termios.h>
#include <unistd.h>

static int pause_page(void)
{
    struct termios saved, mode;
    if (fflush(stdout) == EOF || tcgetattr(STDIN_FILENO, &saved) == -1)
        return 0;

    mode = saved;
    cfmakeraw(&mode);
    fputs("Press any key to continue.\n", stderr);
    if (tcsetattr(STDIN_FILENO, TCSANOW, &mode) == -1)
        return 0;

    int key = getc(stdin);
    return tcsetattr(STDIN_FILENO, TCSAFLUSH, &saved) == 0 && key != EOF;
}

int main(int argc, char *argv[])
{
    if (argc != 3) {
        fputs("Usage: ./read_file FILE N\n", stderr);
        return 1;
    }

    char *end;
    errno = 0;
    long n = strtol(argv[2], &end, 10);
    if (errno || end == argv[2] || *end != '\0' || n < 0) {
        fputs("Invalid N\n", stderr);
        return 1;
    }

    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        perror("Cannot open file");
        return 1;
    }

    setbuf(stdin, NULL);
    long lines = 0;
    int c;
    while ((c = getc(file)) != EOF) {
        if (n > 0 && lines == n) {
            if (!pause_page())
                break;
            lines = 0;
        }
        if (putc(c, stdout) == EOF)
            break;
        if (n > 0 && c == '\n')
            lines++;
    }

    int failed = c != EOF || ferror(file);
    if (fflush(stdout) == EOF)
        failed = 1;
    if (fclose(file) == EOF)
        failed = 1;
    if (failed)
        fputs("File or terminal error.\n", stderr);
    return failed;
}
