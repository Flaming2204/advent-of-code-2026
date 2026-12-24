#define BASE_IMPLEMENTATION
#include "../base/base.h"
#define STRV_IMPLEMENTATION
#include "../base/strv.h"

#include "../base/array.h"

enum operations {
    APPEND,
    MULTIPLY,
    DIVIDE,
    REPLACE,
    OCT,
    BKSP
};

int longer4(int number) {
    char string[16];
    snprintf(string, 16, "%d", number);
    if(strnlen(string, 16) > 4) return 1;
    return 0;
}

char digit_to_char(int d) {
    return (char)(d + '0');
}

int append(int input, int a, int b) {
    int result = 10 * input + a;
    if(!longer4(result)) return result;
    return input;
}
int multiply(int input, int a, int b) {
    int result = input * a;
    if(!longer4(result)) return result;
    return input;
}
int divide(int input, int a, int b) {
    return input / a;
}
int replace(int input, int a, int b) {
    if (a < 0 || a > 9 || b < 0 || b > 9)
        return input;

    char cinput[16];
    snprintf(cinput, 16, "%d", input);

    for(int i = 0; cinput[i] != '\0'; i++) {
        if(cinput[i] == '0'+a) cinput[i] = '0'+b;
    }
    int output;
    if(!sscanf(cinput, "%d", &output)) return input;

    return output;
}
int oct(int input, int a, int b) {
    int  num, rem, output;
    char digits[32];
    int  num_digits = 0;

    num = input;
    digits[31] = '\0';
    while(num) {
        rem = num % 8;
        num_digits++;
        digits[32 - num_digits - 1] = rem + '0';
        num /= 8;
    }
    if(num_digits > 4) return input;
    if(!sscanf(digits + (32 - num_digits - 1), "%d", &output)) return input;
    return output;
}
int bksp(int input, int a, int b) {
    return input / 10;
}

typedef struct {
    int (*op)(int, int, int);
    int a;
    int b;
} button;

array_define(int, array_int);

void press_any(button *buttons, int button_num, array_int *results) {
    int       result, new_result, matched;
    button    but;
    array_int new_results = {0};

    for(size_t i = 0; i < results->count; i++) {
        result = results->items[i];
        for(size_t j = 0; j < button_num; j++) {
            but = buttons[j];
            new_result = but.op(result, but.a, but.b);
            matched = 0;
            for(size_t k = 0; k < new_results.count; k++) {
                if(new_result == new_results.items[k]) {
                    matched = 1;
                    break;
                }
            }
            if(!matched) array_append(new_results, new_result);
        }
    }

    for(size_t m = 0; m < new_results.count; m++) {
        matched = 0;
        for(size_t n = 0; n < results->count; n++) {
            if(new_results.items[m] == results->items[n]) {
                matched = 1;
                break;
            }
        }
        if(!matched) array_append(*results, new_results.items[m]);
    }
}

int main(void) {
    char   input[64];
    int    input_len;
    button buttons[64];
    int    (*operation)(int, int, int);
    int    button_num, a, b;
    input_len = extract(input, 64, "input.txt");

    button_num = 0;

    strv view = strv_init();
    while(strv_advance(&view, '[', input, input_len)) {
        if(view.len == 0) continue;
        strv_ccutr(&view, ']');
        a = 0;
        b = 0;
        // printf("len %d: ", view.len);
        // printsv(&view);
        if(strv_contains(&view, "*")) {
            operation = multiply;
            strv_ccutl(&view, '*');
            a = strv_toint(&view);  
            // printf(" *%d", a);        
        } else if(strv_contains(&view, "/")) {
            operation = divide;
            strv_ccutl(&view, '/');
            a = strv_toint(&view);
            if(a == 0) {
                printf("Division by 0 not possible.\n");
                exit(-1);
            }
            // printf(" /%d", a);        
        } else if(strv_contains(&view, "->")) {
            operation = replace;
            size_t id = strv_find(&view, "->");
            strv copy = strv_copy(&view);
            strv_icutr(&view, id);
            a = strv_toint(&view);
            strv_icutl(&copy, id+1);
            b = strv_toint(&copy);
            // printf(" %d->%d", a, b);
        } else if(strv_contains(&view, "oct")) {
            operation = oct;
            // printf(" oct");
        } else if(strv_contains(&view, "bksp")) {
            operation = bksp;
            // printf(" bksp");
        } else {
            operation = append;
            a = strv_toint(&view);
            // printf(" %d", a);
        }
        buttons[button_num++] = (button){operation, a, b};
        // printf("\n");
    }

    for(int b = 0; b < button_num; b++) {
        button but = buttons[b];
        // printf("Op %zu, a %d, b %d\n", but.op, but.a, but.b);
    }

    // NOW THREE NESTED LOOPS FOR THE THREE BUTTONS PRESSED. STORE ALL 
    // RESULTS IN A DYNAMIC ARRAY [NEW IN BASE H?]. COMPARE EACH NEW
    // RESULT TO ALL PREVIOUS ONES.

    array_int results = {0};
    array_append(results, 0);
    for(int i = 0; i < 15; i++) {
        press_any(buttons, button_num, &results);
    }

    int sum = 0;
    for(int n = 0; n < results.count; n++) {
        sum += results.items[n];
    }
    printf("The sum of all possible results is %d.\n", sum);

    return 0;
}