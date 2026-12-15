#include <stdio.h>
#include <string.h>

typedef struct {
    char id[3];
    int  count;
} entry;

int main(void) {
    FILE  *input;
    char  buf[64];
    entry list[2048];
    int   list_entries, matched, i, j;
    
    // File reading and data extraction
    input = fopen("input.txt", "r");
    list_entries = 0;
    while(fgets(buf, 64, input)) {
        if(strlen(buf) < 3) continue;
        matched = 0;
        for(i = 0; i < list_entries; i++) {
            if(!strncmp(buf, list[i].id, 3)) {
                list[i].count++;
                matched = 1;
                break;
            }
        }
        if(!matched) {
            strncpy(list[list_entries].id, buf, 3);
            list[list_entries].count = 1;
            list_entries++;
        }
    }
    fclose(input);

    // Sorting
    


    for(j = 0; j < list_entries; j++) {
        printf("%s: %d\n", list[j].id, list[j].count);
    }
    return 0;
}