#include "common.h"
extern "C" char D_007A9DD0[];
extern "C" char* func_00113E60(void* self, char* s, s32 c);
extern "C" char* func_00113EA0(void* self, char* s, void* out);
extern "C" s32 func_00681DD8(const char* a, const char* b, s32 n);
extern "C" s32 func_00113AD0(char* self, char* s) {
    char* p = func_00113E60(self, s, '_');
    if (!p) return 0;
    switch (*p) {
    case 'b': case 'B':
        *(s32*)(self + 0x50) = 0;
        break;
    default:
    case 'o': case 'O':
        p++;
        if (*p == 'g' || *p == 'G') *(s32*)(self + 0x50) = 1;
        else *(s32*)(self + 0x50) = 2;
        break;
    case 'w': case 'W':
        p++;
        if (*p == 'g' || *p == 'G') *(s32*)(self + 0x50) = 3;
        else *(s32*)(self + 0x50) = 4;
        *(u8*)(self + 0x2D) = 1;
        break;
    case 'g': case 'G':
        *(s32*)(self + 0x50) = 1;
        break;
    case 'a': case 'A':
        p++;
        if (*p == 'g' || *p == 'G') *(s32*)(self + 0x50) = 5;
        else *(s32*)(self + 0x50) = 6;
        break;
    case 'n': case 'N':
        break;
    }
    p = func_00113E60(self, p, '_');
    if (!p) return 0;
    char c = *p;
    s32 v = *(volatile s32*)(self + 0x4C);
    if (c >= 'A' && c <= 'Z') {
        v = c - 'A';
        if (v >= 8) {
            if (c == 'S') v = 8;
            else v = 9;
        }
    }
    if (*(s32*)(self + 0x4C) < 0) *(s32*)(self + 0x4C) = v;
    p = func_00113EA0(self, p + 1, self + 0x3C);
    if (p) {
        p = func_00113E60(self, p, '_');
        if (p) {
            c = *p;
            if (c == 'p' || c == 'P') {
                func_00113EA0(self, p + 1, self + 0x40);
            } else if (!func_00681DD8(p, D_007A9DD0, 5)) {
                *(u8*)(self + 0x30) = 1;
            }
        }
    }
    *(s16*)(self + 0x34) = 1 << *(u16*)(self + 0x50);
    return 1;
}
