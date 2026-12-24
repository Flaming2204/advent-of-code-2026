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

typedef struct lnode {
    size_t        id;
    size_t        num_nb;
    struct lnode* nb[4];
} lnode;

array_define(node, array_node);
array_define(lnode, array_lnode);
array_define(lnode*, array_lnodeptr);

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

size_t find_id(const array_node *list, size_t id) {
    for(size_t i = 0; i < list->count; i++) {
        if(id == list->items[i].id) return i;
    }
    fprintf(stderr, "ERROR: Invalid id %d not in list.\n", id);
    exit(-1);
}

size_t find_gridid(const array_lnodeptr *grid, size_t id) {
    for(size_t i = 0; i < grid->count; i++) {
        if(id == grid->items[i]->id) return i;
    }
    fprintf(stderr, "ERROR: Invalid id %d not in grid.\n", id);
    exit(-1);
}

void array_lnode_make_links(array_lnode *llist, const array_node *list) {
    lnode  *current;
    size_t nbidx;
    for(size_t i = 0; i < llist->count; i++) {
        current = &llist->items[i];
        for(size_t j = 0; j < current->num_nb; j++) {
            nbidx = find_id(list, list->items[i].nb[j]);
            current->nb[j] = &llist->items[nbidx];
        }
    }
}

int main(int argc, char **argv) {
    CHECK_ARGC(argc);

    // Extract input into string
    char   buffer[24000];
    size_t bufsize;
    bufsize = extract(buffer, 24000, argv[1]);
    
    // Create node list
    strv   line, copy;
    size_t ref, num_linked, linked[4];
    array_node list;
    while(strv_advanceln(&line, buffer, bufsize)) {
        copy = strv_copy(&line);
        num_linked = 1 + strv_count(&copy, ",");
        
        if(!strv_ccutr(&copy, '-')) break;
        ref = strv_toint(&copy);

        strv_advance(&copy, '-', line.ptr, line.len);
        strv_ccutr(&copy, ',');
        linked[0] = strv_toint(&copy);

        for(size_t i = 1; i < num_linked; i++) {
            strv_advance(&copy, ',', line.ptr, line.len);
            linked[i] = strv_toint(&copy);
        }
        
        for(size_t j = 0; j < num_linked; j++) {
            insert_link(&list, ref, linked[j]);
        }
    }

    // Create lnode list
    array_lnode llist;
    for(size_t i = 0; i < list.count; i++) {
        lnode new_lnode  = {0};
        new_lnode.id     = list.items[i].id;
        new_lnode.num_nb = list.items[i].num_nb;
        array_append(llist, new_lnode);
    }
    array_lnode_make_links(&llist, &list);

    // Create node grid
    array_lnodeptr grid;
    size_t rows, cols;
    lnode  *next, *nnext;
    int    next_found;
    rows = 1;
    cols = 1;
    // Start with one corner
    for(size_t i = 0; i < llist.count; i++) {
        if(llist.items[i].num_nb == 2) {
            array_append(grid, &llist.items[i]);
            break;
        }
    }
    // Expand along one edge
    next = grid.items[0]->nb[0];
    while(next->num_nb == 3) {
        array_append(grid, next);
        cols++;
        for(size_t i = 0; i < 3; i++) {
            nnext = next->nb[i];
            if(nnext == NULL) continue;
            if(nnext == grid.items[grid.count-2]) continue;
            if(nnext->num_nb == 4) continue;
            next = nnext;
            break;
        }
    }
    // Second corner
    array_append(grid, next);
    cols++;

    // Expand across all rows
    while(grid.count < llist.count) {
        next = NULL;
        for(size_t i = 0; i < grid.items[(rows-1)*cols]->num_nb; i++) {
            nnext = grid.items[(rows-1)*cols]->nb[i];
            if(nnext == grid.items[(rows-1)*cols+1]) continue;
            if(rows > 1) {
                if(nnext == grid.items[(rows-2)*cols]) continue;
            }
            next = nnext;
        }
        array_append(grid, next);
        rows++;
        for(size_t c = 1; c < cols; c++) {
            next_found = 0;
            for(size_t i = 0; i < next->num_nb && !next_found; i++) {
                nnext = next->nb[i];
                if(nnext == grid.items[(rows-2)*cols+c-1]) continue;
                for(size_t j = 0; j < nnext->num_nb; j++) {
                    if(nnext->nb[j] == grid.items[(rows-2)*cols+c]) {
                        next_found = 1;
                        break;
                    }
                }
            }
            next = nnext;
            array_append(grid, next);
        }
    }

    // Find the position of ID 2026
    size_t id1,id2,id3, idt;
    int x1,y1,x2,y2,x3,y3, xt,yt, dx1,dy1,dx2,dy2,dx3,dy3;
    id1 = find_gridid(&grid, 1);
    x1 = id1 % cols;
    y1 = id1 / cols;
    id2 = find_gridid(&grid, 2);
    x2 = id2 % cols;
    y2 = id2 / cols;
    id3 = find_gridid(&grid, 3);
    x3 = id3 % cols;
    x3 = id3 / cols;

    idt = find_gridid(&grid, 2026);
    xt = idt % cols;
    yt = idt / cols;

    // flip x around centre
    x1 = 40 - x1;
    x2 = 40 - x2;
    x3 = 40 - x3;

    xt = 40 - xt;

    dx1 = 47 - x1;
    dy1 = 30 - y1;
    dx2 = 29 - x2;
    dy2 = 59 - y2;
    dx3 = 56 - x3;
    dy3 = 35 - y3;

    printf("%2d %2d\n", dx1, dy1);
    printf("%2d %2d\n", dx2, dy2);
    printf("%2d %2d\n", dx3, dy3);

    printf("2026 at %2d %2d\n", idt, xt, yt);
    printf("     shifted to %2d %2d\n", xt+dx1, yt+dy1);

    return 0;
}