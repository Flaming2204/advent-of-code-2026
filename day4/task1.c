#define BASE_IMPLEMENTATION
#include "../base/base.h"

#define BUFSIZE 30000

int main(int argc, char **argv) {
    CHECK_ARGC(argc);

    char buffer[BUFSIZE];
    int  buffer_len;
    char *lineptr;
    int  line_len;

    buffer_len = extract(buffer, BUFSIZE, argv[1]);

    lineptr  = buffer;
    line_len = strchr(lineptr, '\n') - lineptr;

    while(lineptr) {
        
    }

    return 0;
}