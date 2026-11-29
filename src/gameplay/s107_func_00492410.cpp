#include "common.h"
struct M40 { char b[0x40]; } __attribute__((aligned(16)));
struct Self { char pad[0x68]; f32 f68; char pad2[4]; char m70[0x40]; char pad3[0]; };
struct Self2 { char pad[0xB0]; u8 b; };
struct T { char pad[0xD0]; void* p; };
extern "C" T* func_00164070(void* a);
extern "C" void func_0016E2C0(void* a, s32 b);
extern "C" void func_00188DC0(void* a, s32 b);
extern "C" void func_004A0400(void* a, s32 b);
extern "C" void func_0049CE70(void* a);
extern "C" f32 func_0016E3B0(void* a);
extern "C" void* func_0049AD00(void* a);
extern "C" void func_001FA490(void* d, void* s);
extern "C" void func_001FA0D0(void* m, f32 x, f32 y, f32 z);
extern "C" void func_001F9F00(void* m, f32 a);
extern "C" void func_0049ACF0(void* a, void* m);
extern s32 D_008731D0;
extern f32 D_007FF7B0[3];
extern f32 D_00870484;
struct Full { char pad[0x68]; f32 f68; char pad2[4]; char m70[0x40]; };
extern "C" void func_00492410(Full* self) {
    M40 m;
    T* s0 = func_00164070(self);
    *((u8*)self + 0xB0) = 0;
    func_0016E2C0(s0, 9);
    func_00188DC0(s0, D_008731D0);
    func_004A0400(s0, 0);
    func_0049CE70(s0);
    self->f68 = func_0016E3B0(s0);
    void* o = s0->p;
    func_001FA490(self->m70, func_0049AD00(o));
    func_001FA490(&m, self->m70);
    func_001FA0D0(&m, D_007FF7B0[0], D_007FF7B0[1], D_007FF7B0[2]);
    func_001F9F00(&m, D_00870484);
    func_0049ACF0(o, &m);
}
