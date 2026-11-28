// SYMBOL: func_@SELF@
#include "common.h"
// h = get(tbl_s16[self->u32[@N0@]]); n = child(child(h,0),0); a(self+@N1@, n->u32[@N2@], 0); b(self+@N3@, self+N1, child(h,1));
extern s16 D_@A5@[];
extern "C" void* func_@A0@(int);
extern "C" u8* func_@A1@(void*, int);
extern "C" void func_@A2@(void*, u32, u32);
extern "C" void func_@A3@(void*, void*, void*);
extern "C" void func_@SELF@(u8* self) {
    void* h = func_@A0@(D_@A5@[*(u32*)(self + @N0@)]);
    u8* n = func_@A1@(func_@A1@(h, 0), 0);
    func_@A2@(self + @N1@, *(u32*)(n + @N2@), 0);
    func_@A3@(self + @N3@, self + @N1@, func_@A1@(h, 1));
}
