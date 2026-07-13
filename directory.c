/*
Name: Seth McCoy
BlazerId: snmccoy
Project #: 2
To compile: make
To run: ./search [directory] [-S] [-s size] [-f pattern depth]
*/

#include "directory.h"

void printIndentation(int depth)
{
    int i;

    for (i = 0; i < depth; i++) {
        printf("\t");
    }
}

/*Used to print the permissions*/

void printPermissions(mode_t mode)
{
    printf("%c", S_ISDIR(mode) ? 'd' : '-');
    printf("%c", mode & S_IRUSR ? 'r' : '-');
    printf("%c", mode & S_IWUSR ? 'w' : '-');
    printf("%c", mode & S_IXUSR ? 'x' : '-');
    printf("%c", mode & S_IRGRP ? 'r' : '-');
    printf("%c", mode & S_IWGRP ? 'w' : '-');
    printf("%c", mode & S_IXGRP ? 'x' : '-');
    printf("%c", mode & S_IROTH ? 'r' : '-');
    printf("%c", mode & S_IWOTH ? 'w' : '-');
    printf("%c", mode & S_IXOTH ? 'x' : '-');
}

int shouldDisplay(const char *name,
                  int depth,
                  const struct stat *fileInfo,
                  const struct SearchOptions *options)
{
    if (options->useSizeFilter &&
        !S_ISDIR(fileInfo->st_mode) &&
        fileInfo->st_size > options->maxSize) {
        return 0;
    }

    if (options->useNameFilter &&
        !S_ISDIR(fileInfo->st_mode) &&
        (strstr(name, options->pattern) == NULL ||
         depth > options->maxDepth)) {
        return 0;
    }

    return 1;
}
/* Traverses through the directory and all of the subdirectories.*/ 
void traverseDirectory(const char *path, int depth, struct SearchOptions *options)
{
    DIR *directory;
    struct dirent *entry;

    FilterFunction filter = shouldDisplay;

    directory = opendir(path);

    if (directory == NULL) {
        fprintf(stderr, "Error opening directory: %s\n", path);
        return;
    }

/*implemented to print the directory once. */
if (depth == 0) {
    printf("%s\n", path);
}
    while ((entry = readdir(directory)) != NULL) {

    char fullPath[PATH_MAX];
    struct stat fileInfo;

    if (strcmp(entry->d_name, ".") == 0 ||
        strcmp(entry->d_name, "..") == 0) {
        continue;
    }

    snprintf(fullPath,
             sizeof(fullPath),
             "%s/%s",
             path,
             entry->d_name);

    if (lstat(fullPath, &fileInfo) == -1) {
        fprintf(stderr, "Error reading file information: %s\n", fullPath);
        continue;

    }
if (!filter(entry->d_name,
            depth + 1,
            &fileInfo,
            options)) {
    continue;
}
printIndentation(depth + 1);

/* Shows when the entry is a symbolic link. */
if (S_ISLNK(fileInfo.st_mode)) {
    char linkTarget[PATH_MAX];
    ssize_t length;

    length = readlink(fullPath,
                      linkTarget,
                      sizeof(linkTarget) - 1);

    if (length == -1) {
        printf("%s\n", entry->d_name);
    } else {
        linkTarget[length] = '\0';

        printf("%s (%s)\n",
               entry->d_name,
               linkTarget);
    }
} else {
if (options->showDetails) {
    char timeBuffer[64];
    struct tm *accessTime;
    long fileSize;

    if (S_ISDIR(fileInfo.st_mode)) {
        fileSize = 0;
    } else {
        fileSize = fileInfo.st_size;
    }

    accessTime = localtime(&fileInfo.st_atime);

    if (accessTime != NULL) {
        strftime(timeBuffer,
                 sizeof(timeBuffer),
                 "%Y-%m-%d %H:%M:%S",
                 accessTime);
    } else {
        strcpy(timeBuffer, "unknown");
    }

    printf("%s (size: %ld, permissions: ",
           entry->d_name,
           fileSize);

    printPermissions(fileInfo.st_mode);

    printf(", last access: %s)\n",
           timeBuffer);
} else {
    printf("%s\n", entry->d_name);
}
}
/*If it is a directory, it searches inside of the entry.*/
if (S_ISDIR(fileInfo.st_mode)) {
    traverseDirectory(fullPath, depth + 1, options);
}
}
    closedir(directory);
}
