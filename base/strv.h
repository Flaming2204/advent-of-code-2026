#ifndef STRV_H
#define STRV_H

#include <stdio.h>
#include <string.h>

typedef struct {
    const char *ptr;
    size_t     len;
} strv;

strv strv_init();
/// @param src The string view to copy.
/// @return Returns a copy of the provided view.
strv strv_copy(const strv *src);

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

/// Cuts off the view before index.
/// @param view The view to cut.
/// @param index The index to cut before.
/// @return 1 if the view was successfully cut. 0 if index is out of
///         range.
int strv_icutr(strv *view, size_t index);

/// Starts the view after index.
/// @param view The view to cut.
/// @param index The index to start after.
/// @return 1 if the view was successfully cut. 0 if index is out of
///         range.
int strv_icutl(strv *view, size_t index);

/// Cuts off the view before the first occurence of end_before within the
/// view.
/// @param view The view to cut.
/// @param end_before Character to cut off the view before.
/// @return 1 if the view was successfully cut. 0 if no occurence of
///         end_before was found within the view.
int strv_ccutr(strv *view, char end_before);

/// Starts the view after the first occurence of start_after within the
/// view.
/// @param view The view to cut.
/// @param start_after Character to start the view after.
/// @return 1 if the view was successfully cut. 0 if no occurence of
///         start_after was found within the view.
int strv_ccutl(strv *view, char start_after);

int strv_pcutr(strv *view, char *pattern);

int strv_pcutl(strv *view, char *pattern);

/// Finds the first occurence of the pattern in the provided view.
/// @param view The string view to analyse.
/// @param pattern The pattern to find. C style string.
/// @return Index of the first occurence of the pattern. If the pattern
///         is not included in the provided view, returns -1.
int strv_find(const strv *view, char *pattern);

/// Checks if the pattern is included in the provided view.
/// @param view The string view to analyse.
/// @param pattern The pattern to check for. C style string.
/// @return 1 if the pattern is contained in the view. If not, returns 0.
int strv_contains(const strv *view, char *pattern);

/// Counts the number of occurences of the pattern within the provided view.
/// @param view The string view to analyse.
/// @param pattern The pattern to check for. C style string.
/// @return Returns the number of times pattern appears in view. Characters
///         are never counting as part of two instances of the pattern.
size_t strv_count(const strv *view, char *pattern);

/// Writes a C style version of the view into cstr. If the view is longer
/// than capacity, cstr is still terminated with '\0' at index capacity-1.
/// @param cstr The pointer to write the C style string to.
/// @param capacity The max capacity available for cstr.
/// @param view The view to create the C style string from.
void strv_toc(char *cstr, size_t capacity, const strv *view);

/// Evaluates the contents of the view provided. If it is purely numerical,
/// the contents will be returned as an integer. Leading '-' characters
/// are allowed and lead to a negative sign.
/// @param view The string view to analyse.
/// @return Returns the content as a signed integer. Returns 0 if any
///         character is not a digit or '-'. 
int strv_toint(const strv *view);

#endif //STRV_H

////////////////////////////////////////////////////////////////

#ifdef STRV_IMPLEMENTATION

strv strv_init() {
    strv view;
    view.ptr =  NULL;
    view.len = 0;
    return view;
}

strv strv_copy(const strv *src) {
    if(src) return *src;
    return strv_init();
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
    if(view == NULL) {
        fprintf(stderr, "ERROR: Provided strv is NULL\n");
        exit(-1);
    }    
    if(buffer == NULL) {
        fprintf(stderr, "ERROR: Provided buffer is NULL\n");
        exit(-1);
    }    
    const char *buffer_end;
    const char *first_delim;
    const char *next_delim;
    const char *nnext_delim;

    buffer_end = buffer + bufsize;
    
    if(view->ptr == NULL) {
        view->ptr = buffer;
        first_delim = memchr(view->ptr, delimiter, bufsize - (view->ptr - buffer));
        if(first_delim == NULL) {
            view->len = buffer + bufsize - view->ptr;
        } else {
            view->len = first_delim - view->ptr;
        }
        return 1;
    } 

    next_delim = memchr(view->ptr, delimiter, bufsize - (view->ptr - buffer));
    if(next_delim == NULL) {
        view->ptr = NULL;
        view->len = 0;
        return 0;
    }

    view->ptr = next_delim + 1;

    if(view->ptr < buffer || buffer_end < view->ptr) {
        view->len = 0;
        return 0;
    }
    
    nnext_delim = memchr(view->ptr, delimiter, bufsize - (view->ptr - buffer));
    if(nnext_delim == NULL) {
        view->len = buffer + bufsize - view->ptr;
    } else {
        view->len = nnext_delim - view->ptr;
    }
    
    if(buffer_end < view->ptr + view->len) {
        view->len = buffer + bufsize - view->ptr;
    }
    return 1;
}

int strv_advanceln(strv *view, const char *buffer, size_t bufsize) {
    return strv_advance(view, '\n', buffer, bufsize);
}

int strv_icutr(strv *view, size_t index) {
    if(view->len < index) return 0;
    view->len = index;
    return 1;
}

int strv_icutl(strv *view, size_t index) {
    if(view->len < index) return 0;
    view->ptr += index+1;
    view->len -= index+1;
    return 1;
}

int strv_ccutr(strv *view, char end_before) {
    for(size_t i = 0; i < view->len; i++) {
        if(view->ptr[i] == end_before) {
            view->len = i;
            return 1;
        }
    }
    return 0;
}

int strv_ccutl(strv *view, char start_after) {
    for(size_t i = 0; i < view->len-1; i++) {
        if(view->ptr[i] == start_after) {
            view->ptr += i+1;
            view->len -= i+1;
            return 1;
        }
    }
    return 0;
}

int strv_pcutr(strv *view, char *pattern) {
    int idx;
    idx = strv_find(view, pattern);
    if(idx == -1) return 0;
    view->len = idx;
    return 1;
}

int strv_pcutl(strv *view, char *pattern) {
    int    idx;
    size_t pattern_len;
    idx = strv_find(view, pattern);
    if(idx == -1) return 0;
    pattern_len = strlen(pattern);
    view->ptr += idx + pattern_len;
    view->len -= idx + pattern_len;
    return 1;
}

int strv_find(const strv *view, char *pattern) {
    size_t pattern_len;
    int    matched;

    if(view->len == 0) return -1;

    pattern_len = strlen(pattern);
    if(pattern_len == 0 || view->len < pattern_len) return -1;

    for(size_t i = 0; i < view->len - pattern_len + 1; i++) {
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

size_t strv_count(const strv *view, char *pattern) {
    strv   copy;
    size_t pattern_len, count;
    int    index;
    
    copy        = strv_copy(view);
    pattern_len = strlen(pattern);
    count       = 0;
    while((index = strv_find(&copy, pattern)) != -1) {
        count++;
        if(!strv_icutl(&copy, index + pattern_len)) break;
    }
    return count;
}

void strv_toc(char *cstr, size_t capacity, const strv *view) {
    if(view == NULL || cstr == NULL) {
        fprintf(stderr, "ERROR: Invalid source or destination NULL.\n");
        exit(-1);
    }
    if(capacity == 0) return;

    size_t i;
    for(i = 0; i < view->len && i < capacity - 1; i++) {
        cstr[i] = view->ptr[i];
    }
    cstr[i] = '\0';
}

int strv_toint(const strv *view) {
    int num, sgn, neg, fac; 
    int digit;
    
    sgn = 0;
    neg = 0;
    if(view->ptr[0] == '+' || view->ptr[0] == '-') sgn = 1;
    if(view->ptr[0] == '-') neg = 1;
    
    num = 0;
    fac = 1;
    for(int i = view->len-1; i >= sgn; i--) {
        digit = view->ptr[i] - '0';
        if(digit < 0 || 9 < digit) return 0;
        num += digit * fac;
        fac *= 10;
    }

    if(neg) num *= -1;
    return num;
}


#endif //STRV_IMPLEMENTATION