#ifndef RAINBOW_H
#define RAINBOW_H

int rainbow_to_int(char rainbow);
char int_to_rainbow(int number);

#endif // RAINBOW_H


#ifdef RAINBOW_IMPLEMENTATION

int rainbow_to_int(char rainbow) {
    switch(rainbow) {
        case 'r': return 0;
        case 'o': return 1;
        case 'y': return 2;
        case 'g': return 3;
        case 'b': return 4;
        case 'v': return 5;
        default:  return -1;     
    }
}

char int_to_rainbow(int number) {
    switch(number) {
        case 0:  return 'r';
        case 1:  return 'o';
        case 2:  return 'y';
        case 3:  return 'g';
        case 4:  return 'b';
        case 5:  return 'v';
        default: return 0;       
    }
}

#endif // RAINBOW_IMPLEMENTATION