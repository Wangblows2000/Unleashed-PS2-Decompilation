#include "common.h"
extern "C" char* func_001F35B0(void* a, int i);
extern "C" void func_00112110(char* t, s32 v, s32 idx, s32 key) {
    int j = idx << 2;
    char* q = (char*)(j + (int)t);
    char* o = *(char**)(q + 0x88);
    if (o) {
        s32 n = *(s32*)(o + 0x830);
        s32 i = 0;
        if (key == -1) {
            do {
                char* e = func_001F35B0(*(char**)(q + 0x88), i);
                if (e) *(s32*)(e + 0x194) = v;
                i++;
            } while (i < n);
        } else {
            do {
                char* e = func_001F35B0(*(char**)(q + 0x88), i);
                if (e) { if (key == *(s32*)(e + 0x3C)) *(s32*)(e + 0x194) = v; }
                i++;
            } while (i < n);
        }
    }
}
