#ifndef ARRAY_H
#define ARRAY_H

#include <stdlib.h>

#define array_define(type, name) \
    typedef struct { \
        type   *items; \
        size_t count; \
        size_t capacity; \
    } name;

#define array_append(array, element) \
    do { \
        if(array.count >= array.capacity) { \
            if(array.capacity == 0) array.capacity = 256; \
            else array.capacity *= 2; \
            array.items = realloc(array.items, \
                array.capacity*sizeof(*array.items)); \
        } \
        array.items[array.count++] = element; \
    } while(0)

#endif //ARRAY_H
