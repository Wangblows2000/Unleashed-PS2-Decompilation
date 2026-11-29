#include "common.h"
struct Mm { char b[0x40]; };
extern "C" void func_001FA490(void*, void*);
extern "C" void func_001FA500(Mm*, void*, void*);
extern "C" void func_0023B040(void*, int, Mm*);
struct O { char pad[0x5C]; O* f5c; };
extern "C" void func_0048C1F0(u8* self, void* a1) {
    func_001FA490(self + 0x200, a1);
    if (*(s32*)(self + 0x2C0) >= 0) {
        Mm m;
        func_001FA500(&m, self + 0x200, self + 0x240);
        func_0023B040(self, *(s32*)(self + 0x2C0), &m);
    }
    u8* o = *(u8**)(self + 0x5C);
    if (o) {
        func_001FA490(o + 0x360, a1);
        if (*(s32*)(o + 0x420) >= 0) {
            Mm m2;
            func_001FA500(&m2, o + 0x360, o + 0x3A0);
            func_0023B040(o, *(s32*)(o + 0x420), &m2);
        }
    }
}
