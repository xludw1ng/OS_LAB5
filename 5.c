#include <dirent.h>
#include <errno.h>
#include <stdio.h>

int list_directory(const char *path)
{
    DIR *dir = opendir(path);
    if (dir == NULL) {
        perror(path);
        return 1;
    }

    printf("\nDirectory: %s\n", path);

    struct dirent *entry;
    while (1) {
        errno = 0;
        entry = readdir(dir);
        if (entry == NULL)
            break;
        puts(entry->d_name);
    }

    int failed = errno != 0;
    if (failed)
        perror("Cannot read directory");

    if (closedir(dir) == -1) {
        perror("Cannot close directory");
        failed = 1;
    }
    return failed;
}

int main(int argc, char *argv[])
{
    if (argc != 2) {
        puts("Usage: ./list_dirs DIRECTORY");
        return 1;
    }

    int current = list_directory(".");
    int given = list_directory(argv[1]);
    return current || given;
}
