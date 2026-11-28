// Family template (ENM_NIGH layout, offsets fixed): MW C++ virtual destructor of C_@A0@ (vtable @A0@) : CD_@A1@
// (out of line, flags 0; two polymorphic bases UnkP (vptr 0x1C, destructor plus 9 virtuals) and UnkQ (vptr 0x48)).
// User body: func_@A2@(this); func_@A3@(this); release the intrusive reference at +0xA64 (cleared); delete and clear
// the object at +0xA68; release the intrusive reference at +0xA6C (cleared); func_@A7@(this) if the word at +0xC60
// is set; shared-flag release (u8 flag at +0x990; global count D_@A4@; func_008D7790(&D_@A5@) at zero; global u8
// D_@A6@ cleared; flag cleared). Members: C_@A8@ (vptr +0, inline empty destructor) : CD_008E44F0 (out of line,
// flags 0) at +0xA04; CD_00388DD0 at +0xA5C; a holder at +0xA80 with a C_00866548 (vptr +0xC, inline empty
// destructor) at +0x20; array of 3 x 0x90-byte CD_002F6F40 at +0xAB0 (__destroy_arr); CD_00405C70 at +0xC64 and
// CD_0041BB40 at +0xC6C (out of line, flags -1); seven C_00866548 at +0xCF0..+0xD50. Class names are placeholders.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
extern "C" void func_@A2@(void* self);
extern "C" void func_@A3@(void* self);
extern "C" void func_@A7@(void* self);
extern s32 D_@A4@;
extern u8 D_@A5@[];
extern u8 D_@A6@;
extern "C" void func_008D7790(void* p);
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
struct UnkD_@SELF@ {
    virtual ~UnkD_@SELF@();
};
#ifndef DEF_C_00866548
#define DEF_C_00866548
struct C_00866548 {
    u8 unk0[0xC];
    virtual ~C_00866548() {}
};
#endif
struct UnkH_@SELF@ {
    u8 unk0[0x20];
    C_00866548 v;
    ~UnkH_@SELF@() {}
};
#ifndef DEF_CD_008E44F0
#define DEF_CD_008E44F0
struct CD_008E44F0 {
    virtual ~CD_008E44F0();
};
#endif
#ifndef DEF_C_@A8@
#define DEF_C_@A8@
struct C_@A8@ : CD_008E44F0 {
    virtual ~C_@A8@() {}
};
#endif
struct CD_00388DD0 { u8 d[8]; ~CD_00388DD0(); };
struct CD_002F6F40 { u8 d[0x90]; ~CD_002F6F40(); };
struct CD_00405C70 { u8 d[8]; ~CD_00405C70(); };
struct CD_0041BB40 { u8 d[0x84]; ~CD_0041BB40(); };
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
    u8 pad0[0x990 - 0x4C];
    u8 flag;
    u8 pad1[0xA04 - 0x991];
    C_@A8@ mi;
    u8 pad2[0xA5C - 0xA08];
    CD_00388DD0 m5c;
    W14RefObj* r64;
    UnkD_@SELF@* d68;
    W14RefObj* r6c;
    u8 pad3[0xA80 - 0xA70];
    UnkH_@SELF@ h;
    CD_002F6F40 arr[3];
    u32 w60;
    CD_00405C70 m64;
    CD_0041BB40 m6c;
    C_00866548 v0;
    C_00866548 v1;
    C_00866548 v2;
    C_00866548 v3;
    C_00866548 v4;
    C_00866548 v5;
    C_00866548 v6;
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {
    func_@A2@(this);
    func_@A3@(this);
    W14RefRelease(r64);
    if (d68) {
        delete d68;
        d68 = 0;
    }
    W14RefRelease(r6c);
    if (w60) {
        func_@A7@(this);
    }
    if (flag) {
        if (D_@A4@ > 0) {
            if (--D_@A4@ == 0) {
                func_008D7790(D_@A5@);
                D_@A6@ = 0;
            }
            flag = 0;
        }
    }
}
