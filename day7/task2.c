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

typedef struct instr {
    char         self[8];
    descr        how;
    int          ia, ib;
    char         ca[8], cb[8];
    struct instr *parent;
} instr;

typedef struct {
    instr  *ptr;
    size_t level;
} leaf;

array_define(instr, array_instr);
array_define(leaf,  array_leaf);

instr* find_instr(const array_instr *instructions, const char *self) {
    for(size_t i = 0; i < instructions->count; i++) {
        if(!strncmp(instructions->items[i].self, self, 8)) {
            return &instructions->items[i];
        }
    }
    return NULL;
}

void fill_upstream_instrs(array_leaf *leaves, array_instr *instructions, instr *parent, size_t *lowest, size_t level) {
    instr *c[2] = {0};
    size_t children = 1;
    c[0] = find_instr(instructions, parent->ca);
    if(parent->how == BETWEEN) {
        c[1] = find_instr(instructions, parent->cb);
        children = 2;
    }
    
    for(size_t i = 0; i < children; i++) {
        c[i]->parent = parent;
        if(c[i]->how != AT) {
            fill_upstream_instrs(leaves, instructions, c[i], lowest, level+1);
            continue;
        }
        leaf new_leaf = {.ptr = c[i], .level = level};
        array_append(*leaves, new_leaf);
        if(level+1 > *lowest) *lowest = level+1;
    }
}

void resolve_level(array_leaf *leaves, size_t level) {
    leaf *current, *second;
    instr *parent;
    for(size_t i = 0; i < leaves->count; i++) {
        current = &leaves->items[i];
        if(current->level != level) continue;
        parent = current->ptr->parent;
        if(parent->how == FROM) {
            parent->ia += current->ptr->ia;
            parent->ib += current->ptr->ib;
            parent->how = AT;
            printf("Simplified %2zu %8s from %8s\n", level, parent->self, current->ptr->self);

            current->ptr   = parent;
            current->level = level - 1;
            continue;
        }
        if(parent->how == BETWEEN) {
            for(size_t j = 0; j < leaves->count; j++) {
                second = &leaves->items[j];
                if(second->level != level) continue;
                if(second->ptr == current->ptr) continue;
                if(second->ptr->parent == current->ptr->parent) {
                    parent->ia = (current->ptr->ia + second->ptr->ia) / 2;
                    parent->ib = (current->ptr->ib + second->ptr->ib) / 2;
                    printf("Simplified %2zu %8s betw %8s %8s\n", level, parent->self, 
                        current->ptr->self, second->ptr->self);

                    current->ptr   = parent;
                    current->level = level - 1;
                    second->level  = -1;
                }
                continue;
            }
        }
    }
}

int main(int argc, char **argv) {
    CHECK_ARGC(argc);

    char buffer[24000];
    size_t bufsize;
    bufsize = extract(buffer, 24000, argv[1]);

    // Convert buffer into array of instructions
    array_instr instructions = {0};
    strv lnv, cpv;
    int  idx;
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
        } else if((idx = strv_find(&lnv, " from ")) != -1) {
            new_instr.how = FROM;

            cpv = strv_copy(&lnv);
            strv_pcutl(&cpv, " is ");
            strv_ccutr(&cpv, ',');
            new_instr.ia = strv_toint(&cpv);

            strv_advance(&cpv, ',', lnv.ptr, lnv.len);
            strv_ccutr(&cpv, ' ');
            new_instr.ib = strv_toint(&cpv);

            cpv = strv_copy(&lnv);
            strv_pcutl(&cpv, " from ");
            strv_toc(new_instr.ca, 8, &cpv);

            array_append(instructions, new_instr);
        } else if((idx = strv_find(&lnv, " between ")) != -1) {
            new_instr.how = BETWEEN;

            cpv = strv_copy(&lnv);
            strv_pcutl(&cpv, " between ");
            strv_ccutr(&cpv, ' ');
            strv_toc(new_instr.ca, 8, &cpv);

            cpv = strv_copy(&lnv);
            strv_pcutl(&cpv, " and ");
            strv_toc(new_instr.cb, 8, &cpv);

            array_append(instructions, new_instr);
        }
    }
    
    // for(size_t i = 0; i < 10; i++) {
    //     instr n = instructions.items[i];
    //     printf("%s\t%d %8d,%8d - %8s %8s\n", n.self, n.how, n.ia, n.ib, n.ca, n.cb);
    // }

    printf("A total of %ld instructions was detected.\n", instructions.count);

    char *target = (argc > 2 ? argv[2] : "SHOVEL");
    instr *shovel = find_instr(&instructions, target);
    printf("%s instruction is %s\t%d %8d,%8d - %8s %8s\n", target, shovel->self, shovel->how, shovel->ia, shovel->ib, shovel->ca, shovel->cb);
    
    array_leaf leaves = {0};
    size_t lowest = 0;
    fill_upstream_instrs(&leaves, &instructions, shovel, &lowest, 0);
    printf("%ld leaves found. Lowest level is %ld.\n", leaves.count, lowest);

    for(size_t i = 0; i < leaves.count; i++) {
        instr n = *leaves.items[i].ptr;
        printf("%s\t(%ld)\t%d %8d,%8d - %8s %8s\n", n.self, leaves.items[i].level, n.how, n.ia, n.ib, n.ca, n.cb);
    }
    while(--lowest+1) {
        resolve_level(&leaves, lowest);
    }
    printf("/////////////////////////////////////////////////////////\n");
    for(size_t i = 0; i < leaves.count; i++) {
        instr n = *leaves.items[i].ptr;
        printf("%s\t(%ld)\t%d %8d,%8d - %8s %8s\n", n.self, leaves.items[i].level, n.how, n.ia, n.ib, n.ca, n.cb);
    }
    printf("%s instruction is %s\t%d %8d,%8d - %8s %8s\n", target, shovel->self, shovel->how, shovel->ia, shovel->ib, shovel->ca, shovel->cb);
    
    instr *X = find_instr(&instructions, "X");
    printf("X instruction is %s\t%d %8d,%8d - %8s %8s\n", X->self, X->how, X->ia, X->ib, X->ca, X->cb);


    array_free(instructions);
    array_free(leaves);
    return 0;
}