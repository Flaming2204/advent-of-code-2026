#include <stdio.h>
#include <string.h>
#include <math.h>

#define BUFSIZE 32768 // NEEDS TO BE LARGER FOR ACTUAL INPUT!

typedef struct {
    char *buffer;
    int  rows, cols;
} Grid;

enum GroundTypes {
    OUT_OF_RANGE,
    GROUND,
    TREE
};

int get(Grid *grid, int x, int y) {
    int len, index;

    len   = grid->rows * (grid->cols + 1);
    index = x + y * (grid->cols + 1);
    if(index >= len) {
        return OUT_OF_RANGE;
    }
    switch(grid->buffer[index]) {
        case '.': return GROUND;
        case '#': return TREE;
        default:  return OUT_OF_RANGE;
    }
}

int main(int argc, char **argv) {
    if(argc < 2) {
        printf("No input file provided.\n");
        return -1;
    }

    FILE *input;
    char buffer[BUFSIZE];
    Grid grid;
    int  last_ground, last_tree, last;
    int  square_count;
    int  x0, y0, x1, y1;

    input = fopen(argv[1], "r");
    fread(buffer, 1, BUFSIZE, input);
    fclose(input);
    
    last_ground = (int)(strrchr(buffer, '.') - buffer);
    last_tree   = (int)(strrchr(buffer, '#') - buffer);
    last        = (last_ground - last_tree > 0) ? last_ground : last_tree;

    grid.buffer = buffer;
    grid.cols   = (int)(strchr(buffer, '\n') - buffer);
    grid.rows   = last/grid.cols;

    // Luca's shitty but brilliant comment made me get the idea
    // to this awesome algorithm! Fuck yeah!
    square_count = 0;
    for (y0 = 0; y0 < grid.rows-1; y0++) {
        for(x0 = 0; x0 < grid.cols-1; x0++) {
            for(x1 = x0+1; x1 < grid.cols; x1++) {
                if(get(&grid, x0, y0) == TREE && get(&grid, x1, y0) == TREE) {
                    y1 = y0 + (x1 - x0);
                    if(get(&grid, x0, y1) == TREE && get(&grid, x1, y1) == TREE) {
                        square_count++;
                    }
                }
            }
        }
    }
        
    printf("This field contains %d squares.\n", square_count);

    return 0;
}