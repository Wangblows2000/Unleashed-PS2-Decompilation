#include "common.h"
extern "C" u16 func_004FF280(char* s, int* a, int* b, int* c) {
    char* p = s + 0x30;
    if (*(u16*)(s + 0x36) == 0) {
        if (a) *a = *(u16*)(p + 0x160) & 0x1FF;
        if (b) *b = *(u16*)(p + 0x2D0) & 0x1FF;
        if (c) *c = *(u16*)(p + 0x170) & 0x1FF;
    } else {
        if (a) *a = *(int*)(p + 0xE4);
        if (b) *b = *(int*)(p + 0xE8);
        if (c) *c = *(int*)(p + 0xEC);
    }
    return *(u16*)(p + 6);
}
