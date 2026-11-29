#include "common.h"
class C_008621F8 {
public:
    f32 x, y, z;
    virtual ~C_008621F8() {}
};
struct M8D6B40 { f32 m[16]; };
struct G8D6B40 {
    u8 pad0[0xD0];
    C_008621F8 unkD0;
};
struct O8D6B40 {
    u8 pad0[0x4D0];
    u8 unk4D0[0x520 - 0x4D0];
    u8 unk520[0x10];
    u8 unk530[0xA20 - 0x530];
    s32 unkA20;
    u8 padA24[0xAA0 - 0xA24];
    C_008621F8 unkAA0;
    C_008621F8 unkAB0;
    u8 padAC0[0xB04 - 0xAC0];
    void* unkB04;
    void* unkB08;
};
extern G8D6B40* D_00872F48;
extern "C" C_008621F8 func_008CF260(C_008621F8* a, const C_008621F8& b);
extern "C" void func_008D5810(O8D6B40* self);
extern "C" void func_008D76F0(O8D6B40* self, f32 dt);
extern "C" void func_008D5260(O8D6B40* self);
extern "C" void func_00279180(O8D6B40* self);
extern "C" void func_00417580(O8D6B40* self);
extern "C" void func_008D5AF0(O8D6B40* self);
extern "C" void func_001FA1B0(M8D6B40* m, void* p);
extern "C" void func_001F9D70(M8D6B40* m, void* p);
extern "C" void func_0023B010(O8D6B40* self, M8D6B40* m);
extern "C" C_008621F8 func_001F9D00(void* src);
extern "C" void func_002152F0(void* o, void* p);
extern "C" void func_008D6B40(O8D6B40* self, f32 dt) {
    self->unkA20 = (s32)((f32)self->unkA20 + dt);
    func_008CF260(&self->unkAA0, self->unkAB0);
    func_008CF260(&self->unkAB0, D_00872F48->unkD0);
    func_008D5810(self);
    func_008D76F0(self, dt);
    func_008D5260(self);
    func_00279180(self);
    func_00417580(self);
    func_008D5AF0(self);
    M8D6B40 m;
    func_001FA1B0(&m, self->unk530);
    func_001F9D70(&m, self->unk520);
    func_0023B010(self, &m);
    {
        C_008621F8 pos = func_001F9D00(self->unk4D0);
    }
    if (self->unkB08 && self->unkB04) {
        func_002152F0(self->unkB08, self->unk4D0);
    }
}
