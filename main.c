/*
Name: Seth McCoy
BlazerId: snmccoy
Project #: 2
To compile: make
To run: ./search [directory] [-S] [-s size] [-f pattern depth]
*/

#include "directory.h"

int main(int argc, char *argv[])
{
    struct SearchOptions options = {0};
    int option;
    const char *startDirectory = ".";
	/* Reads the options entered by the user.*/
    while ((option = getopt(argc, argv, "Ss:f:")) != -1) {
        switch (option) {
            case 'S':
                options.showDetails = 1;
                break;

            case 's':
                options.useSizeFilter = 1;
                options.maxSize = atol(optarg);
                break;

            case 'f':
                options.useNameFilter = 1;
                options.pattern = optarg;

		/* This gets the depth value that was entered after the pattern. */
                if (optind >= argc) {
                    fprintf(stderr,
                            "Error: -f requires a pattern and a depth.\n");
                    return 1;
                }

                options.maxDepth = atoi(argv[optind]);
                optind++;
                break;

            default:
                fprintf(stderr,
                        "Usage: %s [directory] [-S] [-s size] "
                        "[-f pattern depth]\n",
                        argv[0]);
                return 1;
        }
    }

    /* If no directory was entered, it uses the current folder. */
    if (optind < argc) {
        startDirectory = argv[optind];
    }
    /* Begin looking through the folders and files. */
    traverseDirectory(startDirectory, 0, &options);

    return 0;
}
