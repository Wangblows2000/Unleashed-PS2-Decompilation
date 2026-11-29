#include "common.h"
extern "C" {
void* func_001ED970(void* p);
void func_0039F920(void* p, const char* s, const char* v);
extern void* D_00872F48;
extern const s32 D_0075E240[6];
extern char* D_0075E260[6];
extern char D_007CAEE0[];
extern char D_007CAEE8[];
extern char D_007CAEF0[];
extern char D_007CAEF8[];
extern char D_007CAF00[];
void func_0027D4F0(u8* self, s32 key, u32 mode) {
    u32 idx = 0;
    u32 i = 0;
    goto test;
body:
    if (key == D_0075E240[i]) idx = i;
    i++;
test:
    if (i < 6) goto body;
    if (mode == 0) self[0x28] = 1;
    if (self[0x28]) {
        char* v = D_0075E260[idx];
        switch (mode) {
        case 0:
            func_0039F920(func_001ED970(D_00872F48), D_007CAEE0, v);
            break;
        case 1:
            func_0039F920(func_001ED970(D_00872F48), D_007CAEE8, v);
            break;
        case 2:
            func_0039F920(func_001ED970(D_00872F48), D_007CAEF0, v);
            break;
        case 3:
            func_0039F920(func_001ED970(D_00872F48), D_007CAEF8, v);
            break;
        case 4:
            func_0039F920(func_001ED970(D_00872F48), D_007CAF00, v);
            break;
        case 5:
            break;
        }
    }
    if (mode == 3) self[0x28] = 0;
}
}
