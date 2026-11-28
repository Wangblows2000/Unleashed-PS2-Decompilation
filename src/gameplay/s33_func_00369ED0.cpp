#include "common.h"
struct P { s16 a; s16 b; };
extern "C" void func_00369F60(void* self, int v);
extern "C" void func_001EE0A0(void* p, int k, int v);
extern "C" void* D_00872F48;
extern "C" void func_00369ED0(void* self, u16 idx) {
    P t[6] = { {10,0},{31,1},{46,2},{47,3},{53,4},{92,5} };
    if ((s32)idx < 0 || (s32)idx >= 6) idx = 0;
    u16 i = idx;
    func_00369F60(self, (u16)t[i].a);
    func_001EE0A0(D_00872F48, 0xB, (u16)t[i].b);
}
