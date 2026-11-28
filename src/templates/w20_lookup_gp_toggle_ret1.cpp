// SYMBOL: func_@SELF@
#include "common.h"
// x = get(self); s = find(x, self->u16); gp_call(gp, 1); if (!s) return 1; gp_call2(gp, 1); return tail(self);
extern "C" void* func_@A0@(void*);
extern "C" void* func_@A1@(void*, u32);
extern "C" void func_@A2@(void*, u32);
extern "C" void func_@A3@(void*, u32);
extern "C" u32 func_@A4@(void*);
extern void* D_@A5@;
extern "C" u32 func_@SELF@(u8* self) {
    void* x = func_@A0@(self);
    void* s = func_@A1@(x, *(u16*)(self + @N0@));
    func_@A2@(D_@A5@, 1);
    u32 r;
    if (s) {
        func_@A3@(D_@A5@, 1);
        r = func_@A4@(self);
    } else {
        r = 1;
    }
    return r;
}
