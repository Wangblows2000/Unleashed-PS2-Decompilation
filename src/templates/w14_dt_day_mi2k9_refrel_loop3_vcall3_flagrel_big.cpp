// Family template (ENM_DAY layout, offsets fixed): MW C++ virtual destructor of C_@A0@ (vtable @A0@) : CD_@A1@ (out
// of line, flags 0; two polymorphic bases UnkP (vptr 0x1C, destructor plus 9 virtuals) and UnkQ (vptr 0x48)). User
// body: release the intrusive reference at +0xA88 (clear it); for each of 3 8-byte entries at +0xA98 whose first
// word is not -1, func_@A2@(this, &entry, 2, 0); release the object at +0xA60 (inline Release, not cleared); delete
// the object at +0xA64 if set; virtual slot 1 on the objects at +0x5A0, +0x6F0, +0x840; shared-flag release (u8 flag
// at +0x990; global count D_@A3@; func_@A6@(&D_@A4@) at zero; global u8 D_@A5@ cleared; flag cleared). Members:
// C_@A7@ (vptr +0, inline empty destructor) : CD_@A8@ (out of line, flags 0) at +0xA04; C_@A9@ (16 bytes, vptr
// +0xC, inline empty destructor) at +0xA70; CD_00388DD0 at +0xA90 and CD_008D08D0 at +0xAB0 (out of line, flags
// -1). Class names are placeholders.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
extern "C" void func_@A2@(void* self, void* entry, s32 a, s32 b);
extern s32 D_@A3@;
extern u8 D_@A4@[];
extern u8 D_@A5@;
extern "C" void func_@A6@(void* p);
#ifndef DEF_W14_REFOBJ
#define DEF_W14_REFOBJ
struct W14RefObj {
    virtual ~W14RefObj();
    u16 counted;
    s16 ref;
};
#endif
#ifndef DEF_W14_REFREL
#define DEF_W14_REFREL
static inline void W14RefRelease(W14RefObj*& p) {
    W14RefObj* q = p;
    if (q) {
        if (q->counted) {
            if (--q->ref == 0) {
                delete q;
            }
        }
        p = 0;
    }
}
#endif
struct W14RefObj2_@SELF@ {
    virtual ~W14RefObj2_@SELF@();
    u16 counted;
    s16 ref;
    void Release() {
        if (counted) {
            if (--ref == 0) {
                delete this;
            }
        }
    }
};
struct UnkD_@SELF@ {
    virtual ~UnkD_@SELF@();
};
struct UnkM_@SELF@ {
    virtual void unk_v0();
    virtual void unk_v1();
};
struct UnkE_@SELF@ {
    s32 id;
    s32 unk4;
};
#ifndef DEF_CD_@A8@
#define DEF_CD_@A8@
struct CD_@A8@ {
    virtual ~CD_@A8@();
};
#endif
#ifndef DEF_C_@A7@
#define DEF_C_@A7@
struct C_@A7@ : CD_@A8@ {
    virtual ~C_@A7@() {}
};
#endif
#ifndef DEF_C_@A9@
#define DEF_C_@A9@
struct C_@A9@ {
    u8 unk0[0xC];
    virtual ~C_@A9@() {}
};
#endif
struct CD_00388DD0 { u8 d[8]; ~CD_00388DD0(); };
struct CD_008D08D0 { u32 d; ~CD_008D08D0(); };
struct UnkP_@SELF@ {
    u8 unk0[0x1C];
    virtual ~UnkP_@SELF@();
    virtual void unk_v1();
    virtual void unk_v2();
    virtual void unk_v3();
    virtual void unk_v4();
    virtual void unk_v5();
    virtual void unk_v6();
    virtual void unk_v7();
    virtual void unk_v8();
    virtual void unk_v9();
    u8 unk1[0x28];
};
struct UnkQ_@SELF@ {
    virtual ~UnkQ_@SELF@();
};
#ifndef DEF_CD_@A1@
#define DEF_CD_@A1@
struct CD_@A1@ : UnkP_@SELF@, UnkQ_@SELF@ {
    virtual ~CD_@A1@();
};
#endif

struct C_@A0@ : CD_@A1@ {
    u8 pad0[0x5A0 - 0x4C];
    UnkM_@SELF@ m5a0;
    u8 pad1[0x6F0 - 0x5A4];
    UnkM_@SELF@ m6f0;
    u8 pad2[0x840 - 0x6F4];
    UnkM_@SELF@ m840;
    u8 pad3[0x990 - 0x844];
    u8 flag;
    u8 pad4[0xA04 - 0x991];
    C_@A7@ mi;
    u8 pad5[0xA60 - 0xA08];
    W14RefObj2_@SELF@* r60;
    UnkD_@SELF@* d64;
    u8 pad6[0xA70 - 0xA68];
    C_@A9@ mv;
    u8 pad7[0xA88 - 0xA80];
    W14RefObj* r88;
    u8 pad8[0xA90 - 0xA8C];
    CD_00388DD0 m90;
    UnkE_@SELF@ e[3];
    CD_008D08D0 mb0;
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {
    W14RefRelease(r88);
    for (u32 i = 0; i < 3; i++) {
        if (e[i].id != -1) {
            func_@A2@(this, &e[i], 2, 0);
        }
    }
    if (r60) {
        r60->Release();
    }
    if (d64) {
        delete d64;
    }
    m5a0.unk_v1();
    m6f0.unk_v1();
    m840.unk_v1();
    if (flag) {
        if (D_@A3@ > 0) {
            if (--D_@A3@ == 0) {
                func_@A6@(D_@A4@);
                D_@A5@ = 0;
            }
            flag = 0;
        }
    }
}
