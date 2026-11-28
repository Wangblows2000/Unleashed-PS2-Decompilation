#include "common.h"
extern "C" void func_002F61D0(char* d, const char* s) {
    int i;
    char c;
    for (i = 0; i < 32; i++) {
        c = *s;
        if (c == 0 || c == 0x2E) {
            break;
        }
        d[i] = c;
        s++;
    }
    d[i] = 0;
}
