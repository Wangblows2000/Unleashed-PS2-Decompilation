// Family template (ENM_NIGH manager statics D_00873234 / D_00874144 / D_00983290 and member class CD_00388DD0
// fixed by address; field offsets fixed): MW C++ virtual destructor of C_@A0@ (vtable @A0@) : CD_@A8@ (out of
// line, flags 0; two polymorphic bases UnkP (vptr 0x1C, destructor plus 9 virtuals) and UnkQ (vptr 0x48)). User
// body: shared-flag release (u8 flag at +0xC10; global count D_@A1@; func_@A4@(&D_@A2@) at zero; global u8 D_@A3@
// cleared; flag cleared). Members (destroyed in reverse): +0xC14 C_@A6@ (vptr +0, inline empty destructor) :
// CD_@A7@ (out of line, flags 0); +0xC6C CD_00388DD0 (out of line, flags -1); +0xC80 a handle holder whose inline
// destructor releases its handle (+0x10) when func_002AF860(manager, handle) is true (func_002AFBD0; manager =
// function-local static behind an inlined accessor, node D_@A5@); +0xCF0 C_@A9@ (vptr +0xC, inline empty
// destructor). Class names are placeholders.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
extern s32 D_@A1@;
extern u8 D_@A2@[];
extern u8 D_@A3@;
extern "C" void func_@A4@(void* p);
#ifndef DEF_W14_HANDLE_MANAGER_N
#define DEF_W14_HANDLE_MANAGER_N
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" s32 func_002AF860(void* mgr, s32 handle);
extern "C" void func_002AFBD0(void* mgr, s32 handle);
extern void* D_00873234;
extern s8 D_00874144;
extern u8 D_00983290[];
#endif
extern u8 D_@A5@[];
static inline void* W14Mgr_@SELF@() {
    if (!D_00873234) {
        if (!D_00874144) {
            func_002AF3C0(D_00983290);
            __register_global_object(D_00983290, (void*)func_002AF400, D_@A5@);
            D_00874144 = 1;
        }
        D_00873234 = D_00983290;
    }
    return D_00873234;
}
struct UnkH_@SELF@ {
    u8 unk0[0x10];
    s32 handle;
    u8 unk14[0x70 - 0x14];
    ~UnkH_@SELF@() {
        if (func_002AF860(W14Mgr_@SELF@(), handle)) {
            func_002AFBD0(W14Mgr_@SELF@(), handle);
        }
    }
};
#ifndef DEF_CD_00388DD0
#define DEF_CD_00388DD0
struct CD_00388DD0 {
    u8 unk0[0x14];
    ~CD_00388DD0();
};
#endif
#ifndef DEF_CD_@A7@
#define DEF_CD_@A7@
struct CD_@A7@ {
    virtual ~CD_@A7@();
};
#endif
#ifndef DEF_C_@A6@
#define DEF_C_@A6@
struct C_@A6@ : CD_@A7@ {
    virtual ~C_@A6@() {}
};
#endif
#ifndef DEF_C_@A9@
#define DEF_C_@A9@
struct C_@A9@ {
    u8 unk0[0xC];
    virtual ~C_@A9@() {}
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
#ifndef DEF_CD_@A8@
#define DEF_CD_@A8@
struct CD_@A8@ : UnkP_@SELF@, UnkQ_@SELF@ {
    virtual ~CD_@A8@();
};
#endif
struct C_@A0@ : CD_@A8@ {
    u8 pad0[0xC10 - 0x4C];
    u8 flag;
    u8 pad1[3];
    C_@A6@ mi;
    u8 pad2[0xC6C - 0xC18];
    CD_00388DD0 mo;
    UnkH_@SELF@ h;
    C_@A9@ mv;
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {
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
