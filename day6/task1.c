#include "../base/array.h"
#define BASE_IMPLEMENTATION
#include "../base/base.h"
#define STRV_IMPLEMENTATION
#include "../base/strv.h"

typedef struct {
    size_t id;
    size_t num_nb;
    size_t nb[4];
} node;

array_define(node, array_node);

void insert_link(array_node *list, size_t id0, size_t id1) {
    int    index, new_nb;
    size_t current, other;
    size_t linked[2] = {id0, id1};
    node   new_node, *matched_node;

    for(size_t i = 0; i < 2; i++) {
        current = linked[i];
        other   = linked[(i+1)%2];

        index   = -1;
        for(size_t j = 0; j < list->count; j++) {
            if(current == list->items[j].id) {             
                index = j;
                break;
            }
        }
        if(index == -1) {
            new_node = (node) {
                .id     = current,
                .num_nb = 1,
            };
            new_node.nb[0] = other;
            array_append(*list, new_node);
            continue;
        }
        matched_node = &list->items[index];
        new_nb = 1;
        for(size_t n = 0; n < matched_node->num_nb; n++) {
            if(other == matched_node->nb[n]) {
                new_nb = 0;
                break;
            }
        }
        if(new_nb) {
            matched_node->nb[matched_node->num_nb] = other;
            matched_node->num_nb++;
        }
    }
}

int main(int argc, char **argv) {
    CHECK_ARGC(argc);

    char   buffer[24000];
    size_t bufsize;
    strv   line, copy;
    size_t ref, num_linked, linked[4];
    int    index, new_nb;
    node   new_node, current;

    array_node list;

    bufsize = extract(buffer, 24000, argv[1]);

    // Create node array
    while(strv_advanceln(&line, buffer, bufsize)) {
        copy = strv_copy(&line);
        num_linked = 1 + strv_count(&copy, ",");
        
        if(!strv_cutr(&copy, '-')) break;
        ref = strv_toint(&copy);

        strv_advance(&copy, '-', line.ptr, line.len);
        strv_cutr(&copy, ',');
        linked[0] = strv_toint(&copy);

        for(size_t i = 1; i < num_linked; i++) {
            strv_advance(&copy, ',', line.ptr, line.len);
            linked[i] = strv_toint(&copy);
        }
        
        for(size_t j = 0; j < num_linked; j++) {
            insert_link(&list, ref, linked[j]);
        }
    }

    for(int i = 0; i < list.count; i++) {
        if(list.items[i].num_nb == 2) {
            printf("%d(%d)-", list.items[i].id, list.items[i].num_nb);
            for(int j = 0; j < list.items[i].num_nb; j++) {
                printf("%d,", list.items[i].nb[j]);
            }
            printf("\n");
        }
    }

    return 0;
}