#ifndef ARRAY_H
#define ARRAY_H

#include <stdlib.h>
// #include <string.h>

/// Creates a new typedef for a dynamic array struct with elements of the 
/// given type. It is defined as the provided name.
/// @param type The type of the elements in the array.
/// @param name The name of the array type.
#define array_define(type, name) \
    typedef struct { \
        type   *items; \
        size_t count; \
        size_t capacity; \
    } name;

/// Appends an element to a given dynamic array. Resizes the array if
/// necessary.
/// @param array The dynamic array to append to.
/// @param element The element to append to the array.
#define array_append(array, element) \
    do { \
        if((array).count >= (array).capacity) { \
            if((array).capacity == 0) (array).capacity = 256; \
            else (array).capacity *= 2; \
            (array).items = realloc((array).items, \
                (array).capacity*sizeof(*(array).items)); \
        } \
        (array).items[(array).count++] = (element); \
    } while(0)

#define array_free(array) \
    do { \
        free((array).items); \
    } while(0)

#endif //ARRAY_H
