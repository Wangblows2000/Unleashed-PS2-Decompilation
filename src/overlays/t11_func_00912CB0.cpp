#include "common.h"
extern "C" void func_001F94C0(void* p);
class C_008621F8 {
public:
    f32 x, y, z;
    C_008621F8() { func_001F94C0(this); }
    C_008621F8(f32 ax, f32 ay, f32 az) : x(ax), y(ay), z(az) {}
    virtual ~C_008621F8() {}
};
struct O_00912CB0 {
    u8 pad0[0xA84];
    f32 fA84;
    f32 fA88;
    u8 padA8C[0xAF0 - 0xA8C];
    C_008621F8 vAF0;
    u8 padB00[0xB80 - 0xB00];
    f32 fB80;
    u8 padB84[0xB90 - 0xB84];
    s32 iB90;
    u8 padB94[0xD1C - 0xB94];
    void* pD1C;
};
extern "C" s32 D_00872FAC;
extern "C" C_008621F8 func_008D0870(const C_008621F8& a, const C_008621F8& b);
extern "C" C_008621F8 func_00911040(O_00912CB0* s, const C_008621F8& v);
extern "C" s32 func_00201E90(void* p, C_008621F8* a, C_008621F8* b, C_008621F8* c, C_008621F8* d, s32 e);
extern "C" void func_00912CB0(O_00912CB0* self) {
    if (self->iB90) {
        C_008621F8 a;
        C_008621F8 b;
        C_008621F8 c = func_008D0870(self->vAF0, C_008621F8(0.0f, 0.5f, 0.0f));
        C_008621F8 d = func_008D0870(func_00911040(self, C_008621F8(self->fB80, self->fA84 - 0.5f, self->fA88)), c);
        if (!func_00201E90(self->pD1C, &a, &b, &c, &d, D_00872FAC)) {
            self->iB90 = 0;
        }
    }
}
