#include "common.h"
extern "C" {
void* func_001ED970(void* p);
void func_0039F920(void* p, const char* s, const char* v);
extern void* D_00872F48;
extern const s32 D_0075E280[4];
extern char* D_0075E290[4];
extern char D_007CAF70[];
extern char D_007CAF78[];
extern char D_007CAF80[];
extern char D_007CAF88[];
extern char D_007CAF90[];
void func_0027DB80(u8* self, s32 key, u32 mode) {
    u32 idx = 0;
    u32 i = 0;
    goto test;
body:
    if (key == D_0075E280[i]) idx = i;
    i++;
test:
    if (i < 4) goto body;
    if (mode == 0) self[0xF] = 1;
    if (self[0xF]) {
        char* v = D_0075E290[idx];
        switch (mode) {
        case 0:
            func_0039F920(func_001ED970(D_00872F48), D_007CAF70, v);
            break;
        case 1:
            func_0039F920(func_001ED970(D_00872F48), D_007CAF78, v);
            break;
        case 2:
            func_0039F920(func_001ED970(D_00872F48), D_007CAF80, v);
            break;
        case 3:
            func_0039F920(func_001ED970(D_00872F48), D_007CAF88, v);
            break;
        case 4:
            func_0039F920(func_001ED970(D_00872F48), D_007CAF90, v);
            break;
        case 5:
            break;
        }
    }
    if (mode == 3) self[0xF] = 0;
}
}
