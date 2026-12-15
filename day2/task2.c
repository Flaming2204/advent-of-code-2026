#include <stdio.h>
#include <string.h>

int load_program(char *program, int n) {
    FILE *input;
    input = fopen("input.txt", "r");
    fread(program, 1, n, input);
    fclose(input); 
    return strnlen(program, n);
}

int rainbow_to_int(char rainbow) {
    switch(rainbow) {
        case 'r': return 0;
        case 'o': return 1;
        case 'y': return 2;
        case 'g': return 3;
        case 'b': return 4;
        case 'v': return 5;        
    }
}

char int_to_rainbow(int number) {
    switch(number) {
        case 0: return 'r';
        case 1: return 'o';
        case 2: return 'y';
        case 3: return 'g';
        case 4: return 'b';
        case 5: return 'v';        
    }
}

void rearrange_program(char *program, int n) {
    int  i, j, end, k, num, l;
    int  rainbow_counts[6];
    char current;

    for(i = 0; i < 6; i++) {
        rainbow_counts[i] = 0;
    }

    for(j = 0; j < n; j++) {
        rainbow_counts[rainbow_to_int(program[j])]++;
    }

    end = 0;
    for(k = 0; k > -6; k--) {
        num = (k < 0) ? k+6 : k;
        current = int_to_rainbow(num);
        for(l = 0; l < rainbow_counts[num]; l++) {
            program[end + l] = current;
        }
        end += rainbow_counts[num];
    }
}

int get_distance(char start_rainbow, char end_rainbow) {
    int start, end, distance;
    start    = rainbow_to_int(start_rainbow);
    end      = rainbow_to_int(end_rainbow);
    distance = (end - start) % 6;
    if(distance < 1) distance += 6;
    return distance;
}

int main(void) {
    char program[1024];
    int  program_len, i, full_distance;
    char start;
    
    program_len = load_program(program, 1024);
    rearrange_program(program, program_len);
    
    start         = 'r';
    full_distance = get_distance(start, program[0]);
    for(i = 0; i < program_len-1; i++) {
        full_distance += get_distance(program[i], program[i+1]);
    }

    printf("The full distance travelled by the given program is %d.\n", 
        full_distance);
    
    return 0;
}