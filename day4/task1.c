#define BASE_IMPLEMENTATION
#include "../base/base.h"
#define STRV_IMPLEMENTATION
#include "../base/strv.h"

#define BUFSIZE 30000

int main(int argc, char **argv) {
    CHECK_ARGC(argc);

    char   buffer[BUFSIZE];
    size_t buffer_len;
    int    eof, char_counter;
    strv   s;
    
    buffer_len = extract(buffer, BUFSIZE, argv[1]);

    s = strv_init();

    eof = advance_lineview(&s, buffer, buffer_len);
    printf("%zu: %d // %d\n", s.ptr, s.len, eof);
    while(!eof) {
        printsv(&s);
        printf("\n");
        eof = advance_lineview(&s, buffer, buffer_len);
        printf("%zu: %d  // %d\n", s.ptr, s.len, eof);
    }

    return 0;
}