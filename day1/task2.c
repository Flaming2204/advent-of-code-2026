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
    entry *current;
    int   list_entries, matched, i, j, k, l;
    int   results_count;
    int   results[3];
    int   final_result;
    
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

    current = &(entry){};
    // Sorting
    for(j = 0; j < list_entries-1; j++) {
        for(k = j+1; k < list_entries; k++) {
            memcpy(current, &list[j], sizeof(entry));
            if(current->count < list[k].count) {
                memcpy(&list[j], &list[k], sizeof(entry));
                memcpy(&list[k], current, sizeof(entry));{};
            }
        }
    }

    // Extracting the three highest IDs
    results_count = 0;
    for(l = list_entries - 1; l > list_entries - 4; l--) {
        sscanf(list[l].id, "%d", &results[results_count++]);
    }

    // Final result
    final_result = results[0] * results[1] * results[2];
    printf("The final result is %d*%d*%d = %d.\n", 
        results[0], results[1], results[2], final_result);
    return 0;
}