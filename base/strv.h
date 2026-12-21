#ifndef STRV_H
#define STRV_H

#include <stdio.h>
#include <string.h>

typedef struct {
    const char *ptr;
    size_t     len;
} strv;

strv strv_init();

void fprintsv(FILE *file, const strv *s);
void fprintsvln(FILE *file, const strv *s);
void printsv(const strv *s);
void printsvln(const strv *s);

// Returns 1 if out-of-bounds strv->ptr.
int advance_lineview(strv *s, const char *buffer, size_t bufsize);

#endif //STRV_H

////////////////////////////////////////////////////////////////

#ifdef STRV_IMPLEMENTATION

strv strv_init() {
    strv s;
    s.ptr =  NULL;
    s.len = 0;
    return s;
}

void fprintsv(FILE *file, const strv *s) {
    size_t i;
    for(i = 0; i < s->len; i++) {
        putc(*(s->ptr + i), file);
    }
}
void fprintsvln(FILE *file, const strv *s) {
    fprintsv(file, s);
    putc('\n', file);
}
void printsv(const strv *s) {
    fprintsv(stdout, s);
}
void printsvln(const strv *s) {
    fprintsvln(stdout, s);
}

int advance_lineview(strv *s, const char *buffer, size_t bufsize) {
    const char *buffer_end;
    const char *linebreak;

    buffer_end = buffer + bufsize;

    if(s->ptr == NULL) {
        s->ptr = buffer;
    } else {
        s->ptr += s->len + 1;
    }

    if(s->ptr < buffer || buffer_end < s->ptr) {
        s->len = 0;
        return 1;
    }
    
    linebreak = strchr(s->ptr, '\n');
    if(linebreak == NULL) {
        s->len = buffer + bufsize - s->ptr;
        return 0;
    }

    s->len = linebreak - s->ptr;

    if(buffer_end < s->ptr + s->len) {
        s->len = buffer + bufsize - s->ptr;
    }
    return 0;
}

#endif //STRV_IMPLEMENTATION