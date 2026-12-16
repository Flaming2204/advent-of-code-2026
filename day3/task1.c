#include <stdio.h>
#include <string.h>
#include <math.h>

#define BUFSIZE 1024 // NEEDS TO BE LARGER FOR ACTUAL INPUT!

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
        fprintf(stderr, "Index at (%d,%d) out of range for grid with dimensions %d x %d!\n", 
            x, y, grid->rows, grid->cols);
        return OUT_OF_RANGE;
    }
    switch(grid->buffer[index]) {
        case '.': return GROUND;
        case '#': return TREE;
        default:  return OUT_OF_RANGE;
    }
}

int main(void) {
    FILE *input;
    char buffer[BUFSIZE];
    Grid grid;
    int  last_ground, last_tree, last;
    int  square_count;
    int  x0, y0, x1, y1;

    input = fopen("inputtest5.txt", "r");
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
                    for(y1 = y0+1; y1 < grid.cols; y1++) {
                        if(get(&grid, x0, y1) == TREE && get(&grid, x1, y1) == TREE) {
                            printf("x0 %d, x1 %d, y0 %d, y1 %d\n", x0,x1,y0,y1);
                            square_count++;
                        }
                    }
                }
            }
        }
    }
    
    printf("This field contains %d squares.\n", square_count);

    return 0;
}