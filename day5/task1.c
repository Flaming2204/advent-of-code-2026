#define BASE_IMPLEMENTATION
#include "../base/base.h"
#define STRV_IMPLEMENTATION
#include "../base/strv.h"

int main(void) {
    char input[64];
    int  input_len;
    input_len = extract(input, 64, "input.txt");

    strv view = strv_init();
    while(strv_advance(&view, '[', input, input_len)) {
        strv_cutr(&view, ']');
        if(strv_contains(&view, "*")) {
            strv_cutl(&view, '*');
            printsv(&view);
        }
    }
    printf("\n");

    return 0;
}