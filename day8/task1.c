#include "../base/array.h"
#define BASE_IMPLEMENTATION
#include "../base/base.h"
#define STRV_IMPLEMENTATION
#include "../base/strv.h"

array_define(char, string);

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
    strv_advanceln(&lnv, input, inputsize);
    strv_ccutl(&lnv, ' ');
    strv_ccutl(&lnv, ' ');
    length = strv_toint(&lnv);

    printf("The password starts at %ld and has length %ld. The seed is ", start, length);
    for(size_t i = 0; i < seed.count; i++) {
        printf("%c", seed.items[i]);
    }
    printf("\n");
    
    size_t it = 1;
    while(seed.count < start + length) {
        for(size_t j = it+it-1; j >= it; j--) {
            array_append(seed, seed.items[j-1]);
        }
        it++;
    }

    printf("The resulting string is ");
    for(size_t i = 0; i < seed.count; i++) {
        printf("%c", seed.items[i]);
    }
    printf("\n");

    printf("The resulting password is ");
    for(size_t i = start; i < start+length; i++) {
        printf("%c", seed.items[i-1]);
    }
    printf("\n");

    array_free(seed);
    return 0;
}