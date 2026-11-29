/*
 * func_001DA860 -- SLUS_218.46, 0x001DA860, 1632 bytes. Names are placeholders.
 * Picks movement speed (func_00184220) and a scale (func_001866B0) for an actor from
 * tuning parameters (func_00167510 lookups by id) depending on the actor state.
 * TENTATIVE: all types and field meanings.
 */
#include "common.h"

struct T { char pad[0x24]; f32 f24; char pad28[0x30 - 0x28]; f32 f30; };
struct Self { char pad[0x114]; void* p114; char pad118[0xE08 - 0x118]; u32 iE08; };

extern "C" f32 func_001E5860(Self*);
extern "C" u8 func_001DC4D0(Self*);
extern "C" s32 func_001E6A50(Self*);
extern "C" T* func_001E6A40(Self*);
extern "C" void func_00184220(Self*, f32);
extern "C" void func_001866B0(Self*, f32);
extern "C" bool func_001856C0(Self*, s32);
extern "C" s32 func_00184920(Self*);
extern "C" s32 func_00182E50(Self*);
extern "C" s32 func_001E47D0(Self*);
extern "C" s32 func_001DB1A0(Self*);
extern "C" f32 func_001DAEC0(Self*, s32, u8);
extern "C" s32 func_00167510(void* a, s32* b, f32* c, s32 d);
extern "C" f32 func_00167660(s32 a);
extern "C" u32 func_001E98B0(s32);
extern f32 D_00872F28;
extern u32 D_00872F3C;
extern f32 D_008711AC;

static inline f32 Param(Self* s, s32 id) {
    s32 a;
    f32 b;
    f32 r;
    if (func_00167510(s->p114, &a, &b, id)) {
        r = b * func_00167660(a);
    } else {
        r = D_00872F28;
    }
    return r;
}

static inline u32 ParamU(Self* s, s32 id) {
    s32 a;
    f32 b;
    u32 r;
    if (func_00167510(s->p114, &a, &b, id)) {
        r = (u32)(b * (f32)func_001E98B0(a));
    } else {
        r = D_00872F3C;
    }
    return r;
}

extern "C" void func_001DA860(Self* s) {
    f32 k = 1.0f - func_001E5860(s);
    u8 m = func_001DC4D0(s);
    if (func_001E6A50(s)) {
        T* t = func_001E6A40(s);
        func_00184220(s, t->f24);
        func_001866B0(s, t->f30);
        return;
    }
    if (func_001856C0(s, 0x50)) {
        func_00184220(s, Param(s, 0x9B));
        return;
    }
    if (!func_00184920(s) && !func_00182E50(s)) {
        f32 a = Param(s, 4);
        if (m) {
            func_00184220(s, func_001DAEC0(s, func_001DB1A0(s), m));
            a = a * Param(s, 0xBD);
        } else {
            func_00184220(s, D_008711AC * func_001DAEC0(s, func_001DB1A0(s), m));
        }
        func_001866B0(s, a * k);
        return;
    }
    if (func_001E47D0(s)) {
        if (!func_00184920(s)) {
            u32 d = s->iE08 - ParamU(s, 0x135);
            f32 a = Param(s, 0x71);
            u32 hi = ParamU(s, 0x136);
            f32 r = (a - 1.0f) / (f32)(hi - ParamU(s, 0x135));
            a = 1.0f + (f32)d * r;
            func_00184220(s, a * Param(s, 0xB4));
        } else {
            func_00184220(s, Param(s, 0xB4));
        }
        func_001866B0(s, Param(s, 4));
        return;
    }
    if (func_00184920(s)) {
        if (func_001856C0(s, 0x34) || func_001856C0(s, 0x33)) m = 0;
    }
    func_00184220(s, func_001DAEC0(s, func_001DB1A0(s), m));
    bool c16 = func_001856C0(s, 0x16);
    bool c18 = func_001856C0(s, 0x18);
    f32 a = Param(s, 4);
    if (m) {
        a = a * Param(s, 0xBD);
    } else if (c16 || c18) {
        a = a * Param(s, 0xD0);
    }
    func_001866B0(s, a * k);
}
