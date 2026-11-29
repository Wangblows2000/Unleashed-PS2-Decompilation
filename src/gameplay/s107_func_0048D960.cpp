#include "common.h"
struct M40 { char b[0x40]; } __attribute__((aligned(16)));
extern "C" void func_001FA490(void* a, void* b);
extern "C" void func_001FA500(void* d, void* a, void* b);
extern "C" void func_0023B040(void* o, s32 i, void* m);
struct S2 { char pad[0x360]; char m360[0x40]; char m3a0[0x80]; s32 i420; };
struct S1 { char pad0[0x5C]; S2* p5c; char pad1[0x1A0]; char m200[0x40]; char m240[0x80]; s32 i2c0; };
struct L { char pad[0xC]; S1** arr; u32 n; };
extern "C" void func_0048D960(L* self, void* a1) {
    M40 ta, tb;
    for (u32 i = 0; i < self->n; i++) {
        S1* o = self->arr[i];
        func_001FA490(o->m200, a1);
        if (o->i2c0 >= 0) {
            func_001FA500(&ta, o->m200, o->m240);
            func_0023B040(o, o->i2c0, &ta);
        }
        S2* o2 = o->p5c;
        if (o2) {
            func_001FA490(o2->m360, a1);
            if (o2->i420 >= 0) {
                func_001FA500(&tb, o2->m360, o2->m3a0);
                func_0023B040(o2, o2->i420, &tb);
            }
        }
    }
}
