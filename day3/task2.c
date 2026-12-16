#include <stdio.h>
#include <string.h>
#include <math.h>

// THIS ONE IS PURE AND UTTER SHIT

#define BUFSIZE 32768 // NEEDS TO BE LARGER FOR ACTUAL INPUT!

typedef struct {
    char *buffer;
    int  rows, cols;
} Grid;

typedef struct {
    int x, y;
} Point;

typedef struct {
    Point corners[4];
} Square;

enum GroundTypes {
    OUT_OF_RANGE,
    GROUND,
    TREE
};

int get(Grid *grid, int x, int y) {
    int len, index;

    if (x < 0 || x >= grid->cols || y < 0 || y >= grid->rows)
    return OUT_OF_RANGE;

    index = x + y * (grid->cols + 1);
    switch(grid->buffer[index]) {
        case '.': return GROUND;
        case '#': return TREE;
        default:  return OUT_OF_RANGE;
    }
}

int same_square(Square *s1, Square *s2) {
    int i, j;
    int matched;

    matched = 0;
    for(i = 0; i < 4; i++) {
        for(j = 0; j < 4; j++) {
            if(s1->corners[i].x == s2->corners[j].x && s1->corners[i].y == s2->corners[j].y)
                matched++;
        }
    }
    if(matched == 4) return 1;
    return 0;
}

int main(int argc, char **argv) {
    if(argc < 2) {
        printf("No input file provided.\n");
        return -1;
    }

    FILE   *input;
    char   buffer[BUFSIZE];
    int    file_len;
    Grid   grid;
    int    last_ground, last_tree, last;
    int    square_count;
    Square squares[BUFSIZE];
    int    x0, y0, x1, y1;
    int    dx, dy;
    int    matched;
    Square sq;
    int    s;
    
    input    = fopen(argv[1], "r");
    file_len = fread(buffer, 1, BUFSIZE, input);
    fclose(input);
    
    last_ground = (int)(strrchr(buffer, '.') - buffer);
    last_tree   = (int)(strrchr(buffer, '#') - buffer);
    if(last_ground > file_len) {
        if(last_tree < file_len) {
            last = last_tree;
        }
    } else if(last_tree > file_len) {
        if(last_ground < file_len) {
            last = last_ground;
        }
    } else if(last_ground > file_len && last_tree > file_len) {
        printf("No ground or trees in provided input file.\n");
        return -1;
    } else {
        last = (last_ground - last_tree > 0) ? last_ground : last_tree;
    }

    grid.buffer = buffer;
    grid.cols   = (int)(strchr(buffer, '\n') - buffer);
    grid.rows   = last/grid.cols;

    square_count = 0;
    for (y0 = 0; y0 < grid.rows; y0++) {
        for(x0 = 0; x0 < grid.cols; x0++) {
            for(y1 = 0; y1 < grid.rows; y1++) {
                for(x1 = 0; x1 < grid.cols; x1++) {
                    if(x0 == x1 && y0 == y1) continue;
                    if(get(&grid,x0,y0)==TREE && get(&grid,x1,y1)==TREE) {
                        dx = x1 - x0;
                        dy = y1 - y0;
                        if(get(&grid,x0-dy,y0+dx)==TREE && get(&grid,x1-dy,y1+dx)==TREE) {
                            matched = 0;                            
                            sq.corners[0] = (Point){x0,y0};
                            sq.corners[1] = (Point){x1,y1};
                            sq.corners[2] = (Point){x0-dy,y0+dx};
                            sq.corners[3] = (Point){x1-dy,y1+dx};
                            for(s = 0; s < square_count; s++) {
                                if(same_square(&sq, &squares[s])) {
                                    matched = 1;
                                }
                            }
                            if(matched) continue;
                            squares[square_count++] = sq;
                        }
                    }
                }
            }
        }
    }

        
    printf("This field contains %d squares, including rotated ones.\n", square_count);

    return 0;
}