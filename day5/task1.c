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

char digit_to_char(int d) {
    return (char)(d + '0');
}

int append(int input, int a, int b) {
    return 10 * input + a;
}
int multiply(int input, int a, int b) {
    return input * a;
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
    while(num) {
        rem = num % 8;
        num_digits++;
        digits[32 - num_digits] = rem + '0';
        num /= 8;
    }
    if(!sscanf(digits + (32 - num_digits), "%d", &output)) return input;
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
    for(size_t i = 0; i < button_num; i++) {
    for(size_t j = 0; j < button_num; j++) {
    for(size_t k = 0; k < button_num; k++) {
        int value = 0;
        value = buttons[i].op(value, buttons[i].a, buttons[i].b);
        value = buttons[j].op(value, buttons[j].a, buttons[j].b);
        value = buttons[k].op(value, buttons[k].a, buttons[k].b);
        int matched = 0;
        for(size_t l = 0; l < results.count; l++) {
            if(value == results.items[l]) {
                matched = 1;
                break;
            }
        }
        if(!matched) array_append(results, value);
    }
    }
    }
    
    int sum = 0;
    for(int n = 0; n < results.count; n++) {
        sum += results.items[n];
    }
    printf("The sum of all possible results is %d.\n", sum);

    return 0;
}