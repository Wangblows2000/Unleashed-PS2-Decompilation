// near miss: 28/68, flag in v0 not v1; compare constant 1 reused as a1 arg
#include "common.h"

extern "C" void func_002F37D0(void* p);
extern "C" u32 func_00680488(void);
extern "C" void func_008D1D70(void* o, s32 a, s32 b);
extern "C" void func_008D2EE0(void* o, s32 a);
extern "C" s32 func_008D4FB0(void* o);

struct Tbl {
    char pad[0x18];
    s32 v[2];
};

struct Obj {
    char pad0[0xA14];
    u8 a14;
    u8 a15;
    char pad1[0xA19 - 0xA16];
    u8 a19;
    char pad2[0xA1E - 0xA1A];
    u8 a1e;
    char pad3[0xA5C - 0xA1F];
    s32 a5c;
    char pad4[0xA74 - 0xA60];
    s32 a74;
    Tbl* a78;
    char pad5[0xA8C - 0xA7C];
    char a8c[0xCC0 - 0xA8C];
    s32 cc0;
    s32 cc4;
    s32 cc8;
};

struct State {
    char pad[8];
    s32 v8;
};

extern "C" void CStateAttack_vfunc00_ENM_NIGH(State* self, Obj* o)
{
    s32 idx;
    s32 r;
    o->a14 = 0;
    o->a15 = 0;
    s32 b = o->a5c != 0;
    if (b) {
        o->a5c = 0;
        r = 0;
    } else if (func_008D4FB0(o) == 4) {
        r = 0;
    } else if (func_008D4FB0(o) == 5) {
        r = 1;
    } else if (func_00680488() & 0x80) {
        r = 0;
    } else {
        r = 1;
    }
    if (r != 1) {
        func_008D1D70(o, 1, 0);
        idx = 0;
    } else {
        func_008D1D70(o, 2, 0);
        idx = 1;
    }
    o->cc0 = 0;
    o->cc4 = 0;
    o->cc8 = 0;
    o->a74 = o->a78->v[idx];
    func_008D2EE0(o, 1);
    o->a19 = 0;
    o->a1e = 0;
    func_002F37D0(o->a8c);
    self->v8 = 0;
}
