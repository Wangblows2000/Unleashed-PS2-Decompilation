// near miss: 60/74, final if(b) r=0 gives beqz+nop, original bnel delay-slot store
#include "common.h"
struct Inner {
    char pad[0x40];
    u32 flags;
    char pad44[8];
    s32 id;
};
struct Ref {
    s32 type;
    Inner* p;
};
struct Self {
    char pad[0x1C];
    Ref* ref;
    char pad20[0x14];
    u32 m34;
};
struct Mgr {
    s32 m0;
    s32 m4;
};
extern "C" Mgr* D_00873184;
extern "C" s32 D_0087318C;
extern "C" s32 func_0052AF30(void);
extern "C" s32 func_005246B0(void);
extern "C" s32 func_0029BE00(Mgr*, u8, s32);
extern "C" void func_0029C310(s32);
extern "C" s32 func_0029BCB0(Self* self) {
    u32* fl = 0;
    s32 id;
    s32 r;
    Ref* ref = self->ref;
    switch (ref->type) {
    case 0x400:
        id = ref->p->id;
        fl = &ref->p->flags;
        break;
    case 0x800:
        id = ref->p->id;
        fl = &ref->p->flags;
        break;
    default:
        id = 0;
        break;
    }
    if (self->m34 & ~2) {
        r = func_0052AF30();
    } else {
        r = func_005246B0();
    }
    if (!fl || !(*fl & 0x80000000) || !D_00873184) {
        if (D_0087318C) func_0029C310(0x500);
        return r;
    }
    u8 b = id;
    if (func_0029BE00(D_00873184, b, D_00873184->m4) == 1) {
        if (D_0087318C) func_0029C310(id);
    } else if (b) {
        r = 0;
    }
    return r;
}
