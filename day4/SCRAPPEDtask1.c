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

int main(int argc, char **argv) {
    CHECK_ARGC(argc);

    char   buffer[BUFSIZE];
    size_t buffer_len;
    int    eof, char_counter, tot_min_instr;
    int    num_used_colors;
    char   used_colors;
    strv   s;
    int    color;
    int    viable, min_instr;
    
    buffer_len = extract(buffer, BUFSIZE, argv[1]);

    s = strv_init();

    eof = advance_lineview(&s, buffer, buffer_len);
    tot_min_instr = 0;
    while(!eof) {
        printsv(&s);

        used_colors = 0;
        for(int i = 0; i < s.len; i++) {
            color = 1;
            color <<= rainbow_to_int(s.ptr[i]);
            used_colors |= color;
        }
        num_used_colors = 0;
        for(int j = 0; j < 6; j++) {
            if((used_colors >> j) & 1) num_used_colors++;
        }
        printf("\t%d color(s) used: ", num_used_colors);
        print_char_binary(used_colors);

        min_instr = s.len;
        if(used_colors > 0) {
            for(int num_instr = s.len - 1; num_instr >= num_used_colors; num_instr--) {
                viable = 1;
                for(int shift = 0; shift < s.len; shift++) {
                    viable = 1;
                    for(int c = 0; c < num_instr && viable; c++) {
                        for(int n = c; n < s.len && viable; n += num_instr) {
                            for(int m = c+num_instr; m < s.len && viable; m += num_instr) {
                                if(!compatible(s.ptr[shift_by(n, shift, s.len) % s.len], 
                                            s.ptr[shift_by(m, shift, s.len) % s.len])) {
                                    viable = 0;
                                }
                            }
                        }
                    }
                    if(viable) {
                        int lines = s.len / num_instr + 1;
                        int overflow = num_instr * lines - s.len;
                        for(int p = 0; p < overflow; p++) {
                            if(!compatible(s.ptr[s.len-1-p], s.ptr[]))
                        }
                    }
                }
                if(viable) min_instr = num_instr;
            }
        } else {
            min_instr = 1;
        }
        printf("\tMin num of instructions is %d.\n", min_instr);
        tot_min_instr += min_instr;
        eof = advance_lineview(&s, buffer, buffer_len);
    }
    printf(">>> In total, at least %d instructions are needed.\n", tot_min_instr);

    return 0;
}