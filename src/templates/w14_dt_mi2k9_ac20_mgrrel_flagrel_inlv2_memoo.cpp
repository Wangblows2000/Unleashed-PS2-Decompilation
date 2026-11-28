// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@) : CD_0023AC20 (out of line, flags 0; two
// polymorphic bases UnkP (vptr 0x1C, destructor plus 9 virtuals) and UnkQ (vptr 0x48)). User body: if the handle
// at +0xD4 is >= 0, release it through the shared static manager (function-local static D_@A3@ behind an inlined
// accessor: pointer cache D_@A1@ and guard byte D_@A2@, constructor func_002AF3C0, destructor func_002AF400
// registered with node D_@A4@) with func_002AFBD0(manager, handle), set the handle to -1 and the f32 at +0xD0
// to -1.0f; then the shared-flag release (u8 flag at +0x50; global count D_@A5@; func_@A8@(&D_@A6@) at zero;
// global u8 D_@A7@ cleared; flag cleared). Members: two 16-byte objects of class C_@A9@ (vptr +0xC, inline empty
// destructor) at +0x60, and CD_000D2850 (out of line, flags -1) at +0xD8. Statics use address-based names.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
#ifndef DEF_W14_HANDLE_MANAGER
#define DEF_W14_HANDLE_MANAGER
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" void func_002AFBD0(void* mgr, s32 handle);
#endif
extern void* D_@A1@;
extern s8 D_@A2@;
extern u8 D_@A3@[];
extern u8 D_@A4@[];
extern s32 D_@A5@;
extern u8 D_@A6@[];
extern u8 D_@A7@;
extern "C" void func_@A8@(void* p);
#ifndef DEF_CD_000D2850
#define DEF_CD_000D2850
struct CD_000D2850 {
    u32 unk0;
    ~CD_000D2850();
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
#ifndef DEF_CD_0023AC20
#define DEF_CD_0023AC20
struct CD_0023AC20 : UnkP_@SELF@, UnkQ_@SELF@ {
    virtual ~CD_0023AC20();
};
#endif
struct C_@A0@ : CD_0023AC20 {
    u8 pad0[0x50 - 0x4C];
    u8 flag;
    u8 pad1[0x60 - 0x50 - 1];
    C_@A9@ o0;
    C_@A9@ o1;
    u8 pad2[0xD0 - 0x60 - 0x20];
    f32 unkf;
#if 0xD4 - 0xD0 - 4 > 0
    u8 pad3[0xD4 - 0xD0 - 4];
#endif
    s32 handle;
#if 0xD8 - 0xD4 - 4 > 0
    u8 pad4[0xD8 - 0xD4 - 4];
#endif
    CD_000D2850 m;
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {
    if (handle >= 0) {
        if (!D_@A1@) {
            if (!D_@A2@) {
                func_002AF3C0(D_@A3@);
                __register_global_object(D_@A3@, (void*)func_002AF400, D_@A4@);
                D_@A2@ = 1;
            }
            D_@A1@ = D_@A3@;
        }
        func_002AFBD0(D_@A1@, handle);
        handle = -1;
        unkf = -1.0f;
    }
    if (flag) {
        if (D_@A5@ > 0) {
            if (--D_@A5@ == 0) {
                func_@A8@(D_@A6@);
                D_@A7@ = 0;
            }
            flag = 0;
        }
    }
}
