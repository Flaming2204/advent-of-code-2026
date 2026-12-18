#ifndef BASE_H
#define BASE_H

#include <stdlib.h>
#include <stdio.h>
#include <string.h>

#define CHECK_ARGC(argc) if(argc < 2) {\
        printf("No input file provided.\n");\
        return -1;\
    }

// Returns the length of the extracted data
int extract(char *buffer, int max, char *filename);

// Returns -1 and sets lineptr=NULL if new lineptr is out of buffer.
// Returns -1 if new linptr in buffer but linebreak is out of buffer.
// Returns length of line.
int advance_lineptr(char *lineptr, char *buffer, int buffer_size);

#endif //BASE_H

#ifdef BASE_IMPLEMENTATION

int extract(char *buffer, int max, char *filename) {
    FILE *input;
    int  data_len;

    input    = fopen(filename, "r");
    data_len = fread(buffer, 1, max, input);
    fclose(input);

    return data_len;
}

int advance_lineptr(char *lineptr, char *buffer, int buffer_size) {
    char *linebreak;

    if(lineptr < buffer || buffer + buffer_size < lineptr) {
        printf("ERROR: lineptr out of buffer.\n");
        exit(-1);
    }

    linebreak = strchr(lineptr, '\n');
    if(linebreak < buffer || buffer + buffer_size < linebreak) {
        printf("ERROR: lineptr in buffer but linebreak out of buffer.\n");
        exit(-1);
    }

    lineptr = linebreak + 1;
    if(buffer + buffer_size < lineptr) {
        lineptr = NULL;
        return -1;
    }

    linebreak = strchr(lineptr, '\n');
    if(buffer + buffer_size < linebreak) {
        return -1;
    }

    return linebreak - lineptr;
}

#endif //BASE_IMPLEMENTATION