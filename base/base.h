#ifndef BASE_H
#define BASE_H

#include <stdlib.h>
#include <stdio.h>

#define CHECK_ARGC(argc) if(argc < 2) {\
        printf("No input file provided.\n");\
        return -1;\
    }

// Returns the length of the extracted data
size_t extract(char *buffer, size_t max, const char *filename);

#endif //BASE_H

#ifdef BASE_IMPLEMENTATION

size_t extract(char *buffer, size_t max, const char *filename) {
    FILE   *input;
    size_t data_len;

    input    = fopen(filename, "r");
    data_len = fread(buffer, 1, max, input);
    fclose(input);

    return data_len;
}

#endif //BASE_IMPLEMENTATION