#include "../base/array.h"
#define BASE_IMPLEMENTATION
#include "../base/base.h"
#define STRV_IMPLEMENTATION
#include "../base/strv.h"

typedef enum {
    AT,      // uses ia, ib
    FROM,    // uses ia, ib, ca
    BETWEEN  // uses ca, cb
} descr;

typedef struct {
    char  self[8];
    descr how;
    int   ia, ib;
    char  ca[8], cb[8];
} instr;

array_define(instr, array_instr);

int main(int argc, char **argv) {
    CHECK_ARGC(argc);

    char buffer[24000];
    size_t bufsize;
    bufsize = extract(buffer, 24000, argv[1]);

    // Convert buffer into array of instructions
    array_instr instructions;
    strv   lnv, cpv, cp1;
    size_t idx;
    while(strv_advanceln(&lnv, buffer, bufsize)) {
        instr new_instr = {0};
        cpv = strv_copy(&lnv);
        strv_ccutr(&cpv, ' ');
        strv_toc(new_instr.self, 8, &cpv);
        if((idx = strv_find(&lnv, " at ")) != -1) {
            new_instr.how = AT;
            cpv = strv_copy(&lnv);
            strv_icutl(&cpv, idx+3);
            strv_ccutr(&cpv, ',');
            new_instr.ia = strv_toint(&cpv);
            strv_advance(&cpv, ',', lnv.ptr, lnv.len);
            new_instr.ib = strv_toint(&cpv);
            array_append(instructions, new_instr);
        } else if((idx = strv_find(&lnv, " from ") != -1)) {
            new_instr.how = FROM;
            cpv = strv_copy(&lnv);
            
        }
    }
    
    for(int i = 0; i < instructions.count; i++) {
        printf("%s ", instructions.items[i].self);
    }
    printf("\n%d\n", instructions.count);

    return 0;
}