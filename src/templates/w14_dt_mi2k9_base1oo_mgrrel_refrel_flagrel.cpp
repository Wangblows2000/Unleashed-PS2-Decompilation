// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@) : CD_@A5@ (out of line, flags 0; two
// polymorphic bases UnkP (vptr 0x1C, destructor plus 9 virtuals) and UnkQ (vptr 0x48)). User body: if the handle at +@N2@ is not -1, release it through the shared static manager
// (function-local static D_@A7@ behind an inlined accessor: pointer cache D_00873234, guard byte D_@A6@, node
// D_@A8@) with func_002AFBD0 and set it to -1; release the
// intrusive reference at +@N1@ (object {vptr, u16 counted +4, s16 count +6}; delete at zero; clear), then the
// shared-flag release (u8 flag at +@N0@; global count D_@A1@; func_@A4@(&D_@A2@) when it reaches zero; global u8
// D_@A3@ cleared; flag cleared). Class names are placeholders.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
extern s32 D_@A1@;
extern u8 D_@A2@[];
extern u8 D_@A3@;
extern "C" void func_@A4@(void* p);
#ifndef DEF_W14_HANDLE_MANAGER
#define DEF_W14_HANDLE_MANAGER
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" void func_002AFBD0(void* mgr, s32 handle);
#endif
extern void* D_00873234;
extern s8 D_@A6@;
extern u8 D_@A7@[];
extern u8 D_@A8@[];
#ifndef DEF_W14_REFOBJ
#define DEF_W14_REFOBJ
struct W14RefObj {
    virtual ~W14RefObj();
    u16 counted;
    s16 ref;
};
#endif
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
#ifndef DEF_CD_@A5@
#define DEF_CD_@A5@
struct CD_@A5@ : UnkP_@SELF@, UnkQ_@SELF@ {
    virtual ~CD_@A5@();
};
#endif
struct C_@A0@ : CD_@A5@ {
    u8 pad0[@N0@ - 0x4C];
    u8 flag;
    u8 pad1[(@N1@ - @N0@ - 1) > 0 ? (@N1@ - @N0@ - 1) : 1];
    W14RefObj* p;
#if @N2@ - @N1@ - 4 > 0
    u8 pad2[@N2@ - @N1@ - 4];
#endif
    s32 handle;
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {
    if (handle != -1) {
        if (!D_00873234) {
            if (!D_@A6@) {
                func_002AF3C0(D_@A7@);
                __register_global_object(D_@A7@, (void*)func_002AF400, D_@A8@);
                D_@A6@ = 1;
            }
            D_00873234 = D_@A7@;
        }
        func_002AFBD0(D_00873234, handle);
        handle = -1;
    }
    W14RefObj* q = p;
    if (q) {
        if (q->counted) {
            if (--q->ref == 0) {
                delete q;
            }
        }
        p = 0;
    }
    if (flag) {
        if (D_@A1@ > 0) {
            if (--D_@A1@ == 0) {
                func_@A4@(D_@A2@);
                D_@A3@ = 0;
            }
            flag = 0;
        }
    }
}
