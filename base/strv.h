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

/// Moves view->ptr to the next occurence of the delimiting character
/// within the buffer. If view->ptr is NULL, it is set to the first
/// character in the provided buffer. view->len is then set to stop 
/// before the new next delimiting character. If the new next delimiting 
/// character is not found within the buffer, the last character of the 
/// buffer is set as the last character of view->ptr.
/// 
/// view->ptr is set to NULL if it would be moved outside of the buffer.
/// @param view The string view to advance.
/// @param delimiter Sets the character delimiting sections of the buffer.
/// @param buffer The buffer to advance the view within.
/// @param bufsize The size of the buffer to advance the view within.
/// @return 1 if the view was successfully moved. Returns 0 if view->ptr
///         would be moved outside of the buffer.
int strv_advance(strv *view, char delimiter, const char *buffer, size_t bufsize);
/// Moves view->ptr to the next occurence of '\n' within the buffer. If 
/// view->ptr is NULL, it is set to the first character in the provided 
/// buffer. view->len is then set to stop before the new next '\n'. If 
/// the new next '\n' is not found within the buffer, the last character 
/// of the buffer is set as the last character of view->ptr.
/// 
/// view->ptr is set to NULL if it would be moved outside of the buffer.
/// @param view The string view to advance.
/// @param buffer The buffer to advance the view within.
/// @param bufsize The size of the buffer to advance the view within.
/// @return 1 if the view was successfully moved. Returns 0 if view->ptr
///         would be moved outside of the buffer.
int strv_advanceln(strv *view, const char *buffer, size_t bufsize);

/// Cuts off the view before the first occurence of end_before within the
/// view.
/// @param view The view to cut.
/// @param end_before Character to cut off the view before.
/// @return 1 if the view was successfully cut. 0 if no occurence of
///         end_before was found within the view.
int strv_cutr(strv *view, char end_before);

/// Starts the view after the first occurence of start_after within the
/// view.
/// @param view The view to cut.
/// @param start_after Character to start the view after.
/// @return 1 if the view was successfully cut. 0 if no occurence of
///         start_after was found within the view.
int strv_cutl(strv *view, char start_after);

/// Finds the first occurence of the pattern in the provided view.
/// @param view The string view to analyse.
/// @param pattern The pattern to find. C style string.
/// @return Index of the first occurence of the pattern. If the pattern
///         is not included in the provided view, returns -1.
size_t strv_find(const strv *view, char *pattern);

/// Checks if the pattern is included in the provided view.
/// @param view The string view to analyse.
/// @param pattern The pattern to check for. C style string.
/// @return 1 if the pattern is contained in the view. If not, returns 0.
int strv_contains(const strv *view, char *pattern);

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

int strv_advance(strv *view, char delimiter, const char *buffer, size_t bufsize) {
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

int strv_advanceln(strv *view, const char *buffer, size_t bufsize) {
    return strv_advance(view, '\n', buffer, bufsize);
}

int strv_cutr(strv *view, char end_before) {
    for(int i = 0; i < view->len; i++) {
        if(view->ptr[i] == end_before) {
            view->len = i;
            return 1;
        }
    }
    return 0;
}

int strv_cutl(strv *view, char start_after) {
    for(int i = 0; i < view->len-1; i++) {
        if(view->ptr[i] == start_after) {
            view->ptr += i+1;
            view->len -= 1;
            return 1;
        }
    }
    return 0;
}

size_t strv_find(const strv *view, char *pattern) {
    size_t pattern_len;
    int    matched;

    if(view->len == 0) return -1;

    pattern_len = strlen(pattern);
    for(size_t i = 0; i < view->len - pattern_len; i++) {
        matched = 1;
        for(size_t j = 0; j < pattern_len && matched; j++) {
            if(view->ptr[i+j] != pattern[j])
                matched = 0;
        }
        if(matched) return i;
    }
    return -1;
}

int strv_contains(const strv *view, char *pattern) {
    int found;
    found = strv_find(view, pattern);
    if(found == -1) return 0;
    return 1;
}

#endif //STRV_IMPLEMENTATION