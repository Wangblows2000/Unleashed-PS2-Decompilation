#include "common.h"
extern "C" s32 func_00119AD0(void);
extern "C" void func_00118F20(void* L);
extern "C" void func_00116C00(void* L, const char* s, s32 n);
extern "C" s32 func_0011A5C0(void* L, s32 i);
extern "C" void func_00119AE0(void* L, s32 v);
extern "C" void func_00119B80(void* L, s32 i);
extern "C" s32 func_0011AD00(void* L, s32 a, s32 b, s32 c);
extern "C" void func_001199F0(void* L, s32 i, void* out, void* fn);
extern "C" void func_001FA490(void* a, void* b);
extern "C" char D_007D2828[];
extern "C" void func_003073C0(void);
extern "C" void func_0030FB80(void* L, void** p) {
    s32 top = func_00119AD0();
    s32 ok;
    func_00118F20(L);
    func_00116C00(L, D_007D2828, -1);
    if (func_0011A5C0(L, -2) < 0) {
        func_00119AE0(L, top);
        ok = 0;
    } else {
        func_00119B80(L, -2);
        func_00118F20(L);
        if (func_0011AD00(L, 1, 1, 1) < 0) {
            func_00119AE0(L, top);
            ok = 0;
        } else {
            func_00119B80(L, -2);
            ok = 1;
        }
    }
    if (ok) {
        void** r = 0;
        func_001199F0(L, -1, &r, (void*)func_003073C0);
        if (r) func_001FA490(*r, *p);
    }
}
