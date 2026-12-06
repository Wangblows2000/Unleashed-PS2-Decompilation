#include "common.h"
class C_008621F8 {
public:
    f32 x, y, z;
    C_008621F8(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    C_008621F8(const C_008621F8* in);
    virtual ~C_008621F8() {}
};
extern "C" void func_001F9760(C_008621F8* out, const C_008621F8* in);
inline C_008621F8::C_008621F8(const C_008621F8* in) {
    func_001F9760(this, in);
}
struct O9249E0 {
    u8 pad0[0xCC];
    f32 unkCC;
    u8 padD0[0x594 - 0xD0];
    void* unk594;
    u8 pad598[0x9A8 - 0x598];
    s32 unk9A8;
    u8 pad9AC[4];
    C_008621F8 unk9B0;
    C_008621F8 unk9C0;
    f32 unk9D0;
    f32 unk9D4;
    u8 pad9D8[0xA00 - 0x9D8];
    s32 unkA00;
    s32 unkA04;
    u8 padA08[0xC84 - 0xA08];
    s32 unkC84;
    u8 padC88[0xC94 - 0xC88];
    s32 unkC94;
    u8 padC98[0xCA0 - 0xC98];
    C_008621F8 unkCA0;
    u8 padCB0[0xCC0 - 0xCB0];
    C_008621F8 unkCC0;
    u8 padCD0[0x15D4 - 0xCD0];
    s32 unk15D4;
    u16 unk15D8;
};
extern "C" C_008621F8 func_008CF260(C_008621F8* a, const C_008621F8& b);
extern "C" f32 func_001EC4E0(f32 r);
extern "C" void func_0039C9E0(void* p, s32 a, s32 b, s32 c, f32 t);
extern "C" f32 SetObjectCharacter_vfunc01(O9249E0* self);
extern "C" void func_0091FE20(O9249E0* self, const C_008621F8& v, f32 s);
extern "C" void func_009249E0(O9249E0* self) {
    self->unk9A8 = 0;
    func_008CF260(&self->unk9B0, self->unkCC0);
    func_008CF260(&self->unk9C0, C_008621F8(0.0f, 0.0f, -20.0f));
    self->unk9D0 = 0.0f;
    self->unk9D4 = func_001EC4E0((f32)(u32)self->unk15D8);
    self->unkA04 = 0;
    self->unkA00 = 30;
    self->unkC94 = 0;
    if (self->unk594) {
        func_0039C9E0(self->unk594, 0xB, 1, 0, 0.1f);
        self->unkCC = 1.0f;
    }
    if (self->unk15D4 == 1) {
        self->unk9A8 = 1;
        self->unk9D0 = self->unk9D4 - 4.0f * SetObjectCharacter_vfunc01(self);
        func_0091FE20(self, C_008621F8(&self->unkCA0), 180.0f);
        self->unkC84 = 1;
    }
}
