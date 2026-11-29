#include "common.h"
struct M40 { char b[0x40]; } __attribute__((aligned(16)));
extern "C" void func_001FA490(void* a, ...);
extern "C" void func_001FA500(void* d, void* a, void* b);
extern "C" void func_0023B040(void* o, s32 i, void* m);
struct S2 { char pad[0x360]; char m360[0x40]; char m3a0[0x80]; s32 i420; };
struct S1 { char pad0[0x5C]; S2* p5c; char pad1[0x1A0]; char m200[0x40]; char m240[0x40]; char m280[0x40]; s32 i2c0; };
extern "C" void func_0048C2A0(S1* self, void* a1) {
    M40 t2, t1, t0;
    func_001FA490(self->m240);
    if (self->i2c0 >= 0) {
        func_001FA500(&t2, self->m200, self->m240);
        func_0023B040(self, self->i2c0, &t2);
    }
    if (self->p5c) {
        func_001FA500(&t1, a1, self->m280);
        S2* o = self->p5c;
        func_001FA490(o->m3a0, &t1);
        if (o->i420 >= 0) {
            func_001FA500(&t0, o->m360, o->m3a0);
            func_0023B040(o, o->i420, &t0);
        }
    }
}
