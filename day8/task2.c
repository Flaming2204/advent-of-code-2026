#include "../base/array.h"
#define BASE_IMPLEMENTATION
#include "../base/base.h"
#define STRV_IMPLEMENTATION
#include "../base/strv.h"

#include <math.h>

array_define(char, string);

size_t comes_from_iteration(const string *seed, size_t position) {
    if(position <= seed->count) {
        fprintf(stderr, "ERROR: Invalid position %ld <= seed count %ld.\n", position, seed->count);
        exit(-1);
    }
    double sq = sqrt(1 + 8*(position - seed->count));
    double N  = (sq - 1) / 2;
    return (size_t) ceil(N);
}

double mirror_position(const string *seed, size_t iteration) {
    return seed->count/2 + ((double)((iteration)*(iteration+3)))/4;
}

size_t comes_from_position(const string *seed, size_t position) {
    size_t parent_iter = comes_from_iteration(seed, position);
    double mirror = mirror_position(seed, parent_iter);
    double distance_to_mirror = position - mirror;
    size_t previous_position = position - (size_t)round(2*distance_to_mirror);
    // printf("%ld |%lf| %ld\n", previous_position, mirror, position);
    return previous_position;
}

int main(int argc, char **argv) {
    CHECK_ARGC(argc);
    
    char   input[256];
    size_t inputsize;
    inputsize = extract(input, 256, argv[1]);

    string seed   = {0};
    size_t start  = 0;
    size_t length = 0;

    // Initialise required base variables
    strv lnv = strv_init();
    strv_advanceln(&lnv, input, inputsize);
    strv_ccutl(&lnv, ' ');
    for(size_t i = 0; i < lnv.len; i++) {
        array_append(seed, lnv.ptr[i]);
    }
    strv_advanceln(&lnv, input, inputsize);
    strv_ccutl(&lnv, ' ');
    strv_ccutl(&lnv, ' ');
    start = strv_toint(&lnv);
    start += 100000000000000;
    strv_advanceln(&lnv, input, inputsize);
    strv_ccutl(&lnv, ' ');
    strv_ccutl(&lnv, ' ');
    length = strv_toint(&lnv);

    printf("The password starts at %ld and has length %ld. The seed is '", start, length);
    for(size_t i = 0; i < seed.count; i++) {
        printf("%c", seed.items[i]);
    }
    printf("' which has a length of %ld.\n", seed.count);

    printf("Position start comes from iteration %ld.\n", comes_from_iteration(&seed, start));

    size_t pos = start;
    while(pos > seed.count) {
        pos = comes_from_position(&seed, pos);
    }
    printf("Start comes from position %ld in seed, which is %c.\n", pos, seed.items[pos-1]);

    string pw = {0};
    printf("The password is ");
    for(size_t i = 0; i < length; i++) {
        size_t pos = start + i;
        while(pos > seed.count) {
           pos = comes_from_position(&seed, pos);
        }
        array_append(pw, seed.items[pos-1]);
    }
    for(size_t j = 0; j < pw.count; j++) {
        printf("%c", pw.items[j]);
    }
    printf("\n");

    array_free(seed);
    return 0;
}
