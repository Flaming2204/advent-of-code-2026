#include "../base/array.h"
#define BASE_IMPLEMENTATION
#include "../base/base.h"
#define STRV_IMPLEMENTATION
#include "../base/strv.h"

typedef struct {
    size_t id;
    size_t num_neighbours;
    size_t neighbours[4];
} node;

array_define(node, array_node);

int main(int argc, char **argv) {
    CHECK_ARGC(argc);

    char   buffer[24000];
    size_t bufsize;
    strv   line, copy;
    size_t ref, num_connections, connections[4];
    int    index;
    node   new_node;

    array_node grid;

    bufsize = extract(buffer, 24000, argv[1]);

    while(strv_advanceln(&line, buffer, bufsize)) {
        copy = strv_copy(&line);
        num_connections = 1 + strv_count(&copy, ",");
        
        if(!strv_cutr(&copy, '-')) break;
        ref = strv_toint(&copy);
        strv_advance(&copy, '-', line.ptr, line.len);
        strv_cutr(&copy, ',');
        connections[0] = strv_toint(&copy);
        for(size_t i = 1; i < num_connections; i++) {
            strv_advance(&copy, ',', line.ptr, line.len);
            connections[i] = strv_toint(&copy);
        }
        index = -1;
        for(size_t j = 0; j < grid.count; j++) {
            if(ref == grid.items[j].id) {
                index = j;
                break;
            }
        }
        if(index == -1) {
            new_node = (node) {
                .id             = ref,
                .num_neighbours = num_connections,
            };
            memcpy(new_node.neighbours, connections, num_connections*sizeof(size_t));
            array_append(grid, new_node);
        }
    }

    for(int i = 0; i < grid.count; i++) {
        printf("%d-", grid.items[i].id);
        for(int j = 0; j < grid.items[i].num_neighbours; j++) {
            printf("%d,", grid.items[i].neighbours[j]);
        }
        printf("\n");
    }

    return 0;
}