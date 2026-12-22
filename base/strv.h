#ifndef STRV_H
#define STRV_H

#include <stdio.h>
#include <string.h>

typedef struct {
    const char *ptr;
    size_t     len;
} strv;

strv strv_init();

void fprintsv(FILE *file, const strv *view);
void fprintsvln(FILE *file, const strv *view);
void printsv(const strv *view);
void printsvln(const strv *view);

/// Moves strv->ptr to the next occurence of the delimiting character
/// within the buffer. If strv->ptr is NULL, it is set to the first
/// character in the provided buffer. strv->len is then set to stop 
/// before the new next delimiting character. If the new next delimiting 
/// character is not found within the buffer, the last character of the 
/// buffer is set as the last character of strv->ptr.
/// @param delimiter Sets the character delimiting sections of the buffer.
/// @param view The string view to advance.
/// @param buffer The buffer to advance the view within.
/// @param bufsize The size of the buffer to advance the view within.
/// @return 0 
int advance_strv(char delimiter, strv *view, const char *buffer, size_t bufsize);
// Returns 1 if out-of-bounds strv->ptr.
int advance_lineview(strv *view, const char *buffer, size_t bufsize);

//
int cut_strv(char end_before, strv *view);

#endif //STRV_H

////////////////////////////////////////////////////////////////

#ifdef STRV_IMPLEMENTATION

strv strv_init() {
    strv view;
    view.ptr =  NULL;
    view.len = 0;
    return view;
}

void fprintsv(FILE *file, const strv *view) {
    size_t i;
    for(i = 0; i < view->len; i++) {
        putc(*(view->ptr + i), file);
    }
}
void fprintsvln(FILE *file, const strv *view) {
    fprintsv(file, view);
    putc('\n', file);
}
void printsv(const strv *view) {
    fprintsv(stdout, view);
}
void printsvln(const strv *view) {
    fprintsvln(stdout, view);
}

int advance_strv(char delimiter, strv *view, const char *buffer, size_t bufsize) {
    const char *buffer_end;
    const char *next_delim;

    buffer_end = buffer + bufsize;

    if(view->ptr == NULL) {
        view->ptr = buffer;
    } else {
        view->ptr += view->len + 1;
    }

    if(view->ptr < buffer || buffer_end < view->ptr) {
        view->len = 0;
        return 0;
    }
    
    next_delim = strchr(view->ptr, delimiter);
    if(next_delim == NULL) {
        view->len = buffer + bufsize - view->ptr;
        return 1;
    }

    view->len = next_delim - view->ptr;

    if(buffer_end < view->ptr + view->len) {
        view->len = buffer + bufsize - view->ptr;
    }
    return 1;
}

int advance_lineview(strv *view, const char *buffer, size_t bufsize) {
    return advance_strv('\n', view, buffer, bufsize);
}

#endif //STRV_IMPLEMENTATION