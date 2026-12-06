// Family template: Squirrel-glue helper (names TENTATIVE): func_@A0@(D_@A1@ (gp lua state), unaligned u64 at self+0xC);
// func_@A2@(tmp, a, b, c) builds a 16-byte stack object; func_@A3@(tmp, -1); func_@A4@(D_@A1@, 1); returns self.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void* D_@A1@;
extern "C" void func_@A0@(void* L, u64 v);
extern "C" void func_@A2@(void* d, int a, int b, int c);
extern "C" void func_@A3@(void* d, int v);
extern "C" void func_@A4@(void* L, int v);
extern "C" u8* func_@SELF@(u8* self, int a, int b, int c) {
    func_@A0@(D_@A1@, *(u64*)(self + 0xC));
    u8 tmp[16];
    func_@A2@(tmp, a, b, c);
    func_@A3@(tmp, -1);
    func_@A4@(D_@A1@, 1);
    return self;
}
