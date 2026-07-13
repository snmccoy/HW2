/*
Name: Seth mcCoy
BlazerId: snmccoy
Project #: 2
To compile: make
To run: ./search [directory] [-S] [-s size] [-f pattern depth]
*/

#ifndef DIRECTORY_H
#define DIRECTORY_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include <dirent.h>
#include <sys/stat.h>
#include <unistd.h>
#include <time.h>
#include <limits.h>

struct SearchOptions {
    int showDetails;
    int useSizeFilter;
    long maxSize;

    int useNameFilter;
    char *pattern;
    int maxDepth;
};
/* Used to check if a file should be shown. */
typedef int (*FilterFunction)(const char *name, int depth, const struct stat *fileInfo,
 const struct SearchOptions *options);

/* Checks if a file matches the search options. */
int shouldDisplay(const char *name,
                  int depth,
                  const struct stat *fileInfo,
                  const struct SearchOptions *options);

void traverseDirectory(const char *path,
                       int depth,
                       struct SearchOptions *options);
#endif
