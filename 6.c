#define _GNU_SOURCE
#include <fcntl.h>
#include <ftw.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <time.h>

static const char *target;
static size_t directories, files;
static int found, failed;

static int visit(const char *path, const struct stat *info,
                 int type, struct FTW *entry)
{
    if (type == FTW_D) {
        directories++;
        return 0;
    }

    if (type == FTW_DNR || type == FTW_NS || entry->level == 0) {
        fprintf(stderr, "Cannot scan: %s\n", path);
        failed = 1;
        return 0;
    }

    if (type != FTW_F || !S_ISREG(info->st_mode))
        return 0;

    files++;
    const char *name = path + entry->base;
    if (strcmp(name, target) != 0)
        return 0;

    found = 1;
    struct statx data;
    const char *date = NULL;
    if (statx(AT_FDCWD, path, AT_SYMLINK_NOFOLLOW, STATX_BTIME, &data) == 0 &&
        (data.stx_mask & STATX_BTIME)) {
        time_t seconds = data.stx_btime.tv_sec;
        date = ctime(&seconds);
    }

    printf("\nPath: %s\nName: %s\nSize: %lld bytes\n",
           path, name, (long long)info->st_size);
    printf("Created: %s", date ? date : "Unavailable\n");
    printf("Permissions: %04o\nInode: %llu\n",
           info->st_mode & 0777U, (unsigned long long)info->st_ino);
    return 0;
}

int main(int argc, char *argv[])
{
    if (argc != 3) {
        fputs("Usage: ./find_file DIRECTORY NAME\n", stderr);
        return 1;
    }

    char *root = realpath(argv[1], NULL);
    if (root == NULL) {
        perror(argv[1]);
        return 1;
    }

    target = argv[2];
    if (nftw(root, visit, 16, FTW_PHYS) == -1) {
        perror(root);
        failed = 1;
    }
    free(root);

    if (!found && !failed)
        puts("File not found.");
    printf("Directories checked: %zu\nFiles checked: %zu\n",
           directories, files);
    return failed;
}
