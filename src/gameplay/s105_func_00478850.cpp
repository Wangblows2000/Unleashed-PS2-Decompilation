#include "common.h"
extern "C" void* func_000D6BD0(u32 n);
extern "C" void* func_003457F0(void* p, s32 a);
extern "C" void func_004799C0(void* p);
extern "C" void func_00479DF0(void* p);
extern "C" void func_00479ED0(void* p);
extern "C" void func_0047A2E0(void* p);
extern "C" void func_0047A830(void* p);
extern "C" void func_0047AC10(void* p);
extern "C" void func_0047AC80(void* p);
extern "C" void func_0047B040(void* p);
extern "C" void func_0047B820(void* p);
struct S478850 {
    char pad[0x180]; s32 w180; s32 w184; s32 w188; u8 b18c; char p1[3]; s32 w190; s32 w194; u8* p198;
};
extern "C" void func_00478850(S478850* self, s32 a) {
    u8* p = (u8*)func_000D6BD0(0xD0);
    if (p) p = (u8*)func_003457F0(p, a);
    self->p198 = p;
    p[0xC4] = 0;
    self->w180 = 0;
    self->w184 = 0;
    self->w188 = 0;
    self->b18c = 0;
    self->w190 = 0;
    self->w194 = 0;
    func_004799C0(self);
    func_00479DF0(self);
    func_00479ED0(self);
    func_0047A2E0(self);
    func_0047A830(self);
    func_0047AC10(self);
    func_0047AC80(self);
    func_0047B040(self);
    func_0047B820(self);
}
