#include "common.h"
extern "C" int func_004FA200(int, int);
extern "C" int func_004F7960(char* p) {
    int s = 0;
    int n = 0;
    s += func_004FA200(*(int*)p, 0x3C4);
    n++;
    if (*(int*)(p + 0x438)) { s += func_004FA200(*(int*)p, *(int*)(p + 0x438)); n++; }
    if (*(int*)(p + 0x480)) { s += func_004FA200(*(int*)p, *(int*)(p + 0x480)); n++; }
    if (*(int*)(p + 0x4C8)) { s += func_004FA200(*(int*)p, *(int*)(p + 0x4C8)); n++; }
    if (*(int*)(p + 0x4F0)) { s += func_004FA200(*(int*)p, *(int*)(p + 0x4F0)); n++; }
    for (int i = 0; i < 13; i++) {
        int v = *(int*)(p + i * 0x28 + 0x518);
        if (v) { s += func_004FA200(*(int*)p, v); n++; }
    }
    return s + (n + 1) / 2 + 2;
}
