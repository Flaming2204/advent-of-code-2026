#define BASE_IMPLEMENTATION
#include "../base/base.h"
#define STRV_IMPLEMENTATION
#include "../base/strv.h"
#define RAINBOW_IMPLEMENTATION
#include "../base/rainbow.h"

#define BUFSIZE 30000
#define BUFSIZE_S 64 

void print_char_binary(char num) {
    for (int i = 7; i >= 0; i--) {
        printf("%u", (num >> i) & 1);
    }
}

int compatible(char a, char b) {
    if(a == b) return 1;
    if(a == '?' || b == '?') return 1;
    return 0;
}

int shift_by(int n, int shift, int length) {
    return (n + shift) % length;
}

int find_min_instr(strv *s) {
    for(int num = 1; num < s->len; num++) {
        char colors[num];
        for(int c = 0; c < num; c++) colors[c] = 0;
        int ok = 1;
        for(int i = 0; i < s->len; i++) {
            if(s->ptr[i] == '?') continue;
            int slot = i % num;
            if(colors[slot] != 0 && colors[slot] != s->ptr[i]) {
                ok = 0;
                break;
            }
            colors[slot] = s->ptr[i];
        }
        if(ok) return num;
    }
}

int main(int argc, char **argv) {
    CHECK_ARGC(argc);

    char   buffer[BUFSIZE];
    size_t buffer_len;
    int    eof, tot_min_instr, min_instr;
    strv   s;
    
    buffer_len = extract(buffer, BUFSIZE, argv[1]);

    for(int i = 0; i < buffer_len; i++) {
        if(buffer[i] == '\n') {
            for(int j = i+1; j < buffer_len; j++) {
                buffer[j-1] = buffer[j];
            }
            i--;
            buffer_len--;
        }
    }

    s = strv_init();

    eof = advance_lineview(&s, buffer, buffer_len);
    tot_min_instr = 0;
    while(!eof) {
        // printsv(&s);
        min_instr = find_min_instr(&s);
        // printf(" Instructions: %d\n", min_instr);
        tot_min_instr += min_instr;
        eof = !advance_lineview(&s, buffer, buffer_len);
    }
    printf(">>> In total, at least %d instructions are needed.\n", tot_min_instr);

    return 0;
}