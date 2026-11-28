#include "common.h"
struct M { char b[0x40]; };
extern "C" char D_007C2DE0[];
extern "C" void func_001FA490(void*, void*);
extern "C" char* func_00545270(char*, int);
extern "C" void func_0054D9E0(char*, M*);
extern "C" void func_001F1850(M*, M*);
extern "C" void func_00260990(char* self, void* dst, int idx) {
    if (idx < 0) {
        func_001FA490(dst, D_007C2DE0);
        return;
    }
    M b, a;
    char* o = *(char**)(self + 0x30);
    char* e;
    if (*(s8*)(*(char**)(o + 0x1C) + idx) & 2) e = func_00545270(o, idx);
    else e = *(char**)(o + 0x10) + idx * 0x30;
    func_0054D9E0(e, &b);
    func_001F1850(&a, &b);
    func_001FA490(dst, &a);
}
