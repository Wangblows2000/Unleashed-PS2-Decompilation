#include "common.h"
typedef int (*WFn)(void*, void*, int);
extern "C" char D_007ABC30[];
extern "C" void func_00135B70(void*, const char*);
extern "C" bool func_00140740(void*, void*, void*, WFn);
inline bool wr(void* ctx, void* st, WFn fn, u32 v) {
    u32 t = v;
    if (fn(st, &t, 4) != 4) {
        func_00135B70(ctx, D_007ABC30);
        return false;
    }
    return true;
}
extern "C" bool func_00140280(char* self, void* ctx, void* st, WFn fn) {
    if (!wr(ctx, st, fn, 0x53514952)) return false;
    if (!wr(ctx, st, fn, 1)) return false;
    if (!func_00140740(*(void**)(self + 0x24), ctx, st, fn)) return false;
    if (!wr(ctx, st, fn, 0x5441494C)) return false;
    return true;
}
