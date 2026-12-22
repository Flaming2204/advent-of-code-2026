#define BASE_IMPLEMENTATION
#include "../base/base.h"
#define STRV_IMPLEMENTATION
#include "../base/strv.h"

int main(void) {
    char input[64];
    int  input_len;
    input_len = extract(input, 64, "input.txt");

    return 0;
}