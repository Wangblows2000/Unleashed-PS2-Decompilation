#include "common.h"
struct P { u32 flags; u32 n4; char p8[0x1C - 8]; void* n1C; char p20[4]; void* n24; };
extern "C" void func_0051A890(void*, void*, int*);
extern "C" void func_0051A560(void*, void*, int*);
extern "C" void func_0051A7E0(void*, void*, int*);
extern "C" void func_0051A4F0(void*, void*, int*);
extern "C" void func_0051B010(void*, void*, int*);
extern "C" void func_0051C500(void*, void*, int*);
extern "C" void func_005224D0(P* p, int* v) {
    u32 fl = p->flags;
    void* c = p->n24;
    void* b = p->n1C;
    if ((fl & 0x1C0000) == 0x1C0000 || (fl & 0x1C00000) == 0x1C00000 || (fl & 0xE000000) == 0xE000000) {
        switch (p->n4 & 0xE77) {
        case 1:
            break;
        case 2:
            func_0051A890(c, b, v);
            break;
        case 4:
            func_0051A560(c, b, v);
            break;
        case 0x10:
            break;
        }
    } else {
        int* q = 0;
        if ((fl & 0x40000) || (fl & 0x400000) || (fl & 0x2000000)) {
            q = v;
        } else if ((fl & 0x80000) || (fl & 0x800000) || (fl & 0x4000000)) {
            q = v + 1;
        } else if ((fl & 0x100000) || (fl & 0x1000000) || (fl & 0x8000000)) {
            q = v + 2;
        }
        if (q == 0) return;
        switch (p->n4 & 0xE77) {
        case 1:
            break;
        case 2:
            func_0051A7E0(c, b, q);
            break;
        case 4:
            func_0051A4F0(c, b, q);
            break;
        case 0x10:
            func_0051B010(c, b, q);
            break;
        case 0x20:
            func_0051C500(c, b, q);
            break;
        }
    }
}
