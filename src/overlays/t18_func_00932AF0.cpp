#include "common.h"
extern "C" void func_001FA490(void* out, const void* in);
struct M932AF0 {
    f32 m[16];
    M932AF0() {}
    M932AF0(const M932AF0& o) { func_001FA490(this, &o); }
};
struct E932AF0 {
    u8 pad0[0x5E0];
    s32 unk5E0;
    u8 pad5E4[0x620 - 0x5E4];
    s32 unk620;
    u8 pad624[4];
    s32 unk628;
    u8 pad62C[0x668 - 0x62C];
    s32 unk668;
};
struct O932AF0 {
    u8 pad0[0x4D0];
    M932AF0 unk4D0;
    u8 pad510[0x594 - 0x510];
    void* unk594;
    u8 pad598[0xAD0 - 0x598];
    E932AF0* unkAD0[2];
    E932AF0* unkAD8[2];
};
extern "C" void func_0039CCB0(void* h, s32 id, M932AF0* out, s32 f);
extern "C" void func_00937A40(E932AF0* e, M932AF0 a, M932AF0 b);
extern "C" void func_00939630(E932AF0* e, M932AF0 a, M932AF0 b);
extern "C" void func_00932AF0(O932AF0* self) {
    for (u32 i = 0; i < 2; i++) {
        E932AF0** p = &self->unkAD0[i];
        if (*p) {
            if ((*p)->unk668) {
                M932AF0 m;
                func_0039CCB0(self->unk594, (*p)->unk620, &m, 0);
                func_00937A40(*p, self->unk4D0, m);
            } else {
                *p = 0;
            }
        }
    }
    for (u32 i = 0; i < 2; i++) {
        E932AF0** p = &self->unkAD8[i];
        if (*p) {
            if ((*p)->unk628) {
                M932AF0 m;
                func_0039CCB0(self->unk594, (*p)->unk5E0, &m, 0);
                func_00939630(*p, self->unk4D0, m);
            } else {
                *p = 0;
            }
        }
    }
}
