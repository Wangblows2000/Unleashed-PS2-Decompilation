#include "common.h"
struct CO_001F5B10_001F4700 { u32 a, b, c; CO_001F5B10_001F4700(); ~CO_001F5B10_001F4700(); };
typedef CO_001F5B10_001F4700 X223730;
struct T8_223730 { char b[8]; };
extern "C" char D_007C5CD8[];
extern "C" char D_007C5CD0[];
extern "C" void* func_00223870();
extern "C" void func_001F4D40(X223730*, void*, void*);
extern "C" void func_001F4C90(void*, const char*, X223730*);
extern "C" X223730 func_001F5340(void*, const char*);
extern "C" s32 func_001F4B60(X223730*);
extern "C" X223730 func_001F5080(X223730*, s32);
extern "C" T8_223730* func_00223860(X223730*);
extern "C" void func_0011AAD0(void*, T8_223730);
extern "C" void func_00119760(void*, s32, void**);
extern "C" void func_00119B70(void*);
extern "C" void func_00223730(void* L, void* tbl, void* ctx) {
    void* v;
    X223730 a;
    func_001F4D40(&a, func_00223870(), ctx);
    func_001F4C90(tbl, D_007C5CD8, &a);
    X223730 list = func_001F5340(tbl, D_007C5CD0);
    s32 n = func_001F4B60(&list);
    if (n > 1) {
        for (s32 i = 0; i < n - 1; i++) {
            X223730 e = func_001F5080(&list, i);
            func_0011AAD0(L, *func_00223860(&e));
            func_00119760(L, -1, &v);
            func_001F4D40(&a, v, ctx);
            func_00119B70(L);
        }
    }
}
