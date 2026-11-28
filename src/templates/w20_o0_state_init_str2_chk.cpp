// Family template (-O0): if (o->w0 == 1 || o->w0 == 2) return 1; o->w0 = 0; func_@A0@(o + 4); func_@A1@(a, D_@A2@);
// if (!(u8)func_@A3@(a)) return 0; func_@A1@(b, D_@A4@, D_@A5@, a); func_@A6@(o + 4, 0x@N0@, 9, 0, 0); o->w0 = 1; return 1.
// Names UNKNOWN (TENTATIVE). The 0x100-byte stack buffers are text.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8 D_@A2@[], D_@A4@[], D_@A5@[];
extern "C" void func_@A0@(void* p);
extern "C" void func_@A1@(void* d, void* s, ...);
extern "C" int func_@A3@(void* p);
extern "C" void func_@A6@(void* p, int a, int b, int c, int d);
struct W20O_@SELF@ { int w0; u8 x4[4]; };
extern "C" int func_@SELF@(W20O_@SELF@* o) {
    char a[0x100];
    char b[0x100];
    if (o->w0 == 1 || o->w0 == 2) return 1;
    o->w0 = 0;
    func_@A0@(o->x4);
    func_@A1@(a, D_@A2@);
    if (!(u8)func_@A3@(a)) return 0;
    func_@A1@(b, D_@A4@, D_@A5@, a);
    func_@A6@(o->x4, @N0@, 9, 0, 0);
    o->w0 = 1;
    return 1;
}
