// Family template: MW C++ virtual destructor of C_@A0@ (vtable @A0@) : CD_001089E0 (out of line, flags 0; two
// polymorphic bases UnkP (vptr 0x1C, destructor plus 9 virtuals) and UnkQ (vptr 0x48)). User body: func_@A5@(this);
// func_@A6@(this); func_@A7@(this). Members: CD_003D7AE0 at +@N0@, CD_000DA130 at +@N1@ (out of line, flags -1);
// a one-slot sound holder at +@N2@ whose inline destructor finds its slot, stops the slot's handle through the
// shared sound manager (function-local static D_@A3@ behind an inlined accessor: pointer cache D_@A1@, guard
// D_@A2@, constructor func_002C2510, destructor func_002C2570, node D_@A4@; func_002C5000(impl, handle, -1, -1)
// when enabled) and resets the slot to -1. Interpretation TENTATIVE. Class names are placeholders.
// SYMBOL: __dt__10C_@A0@Fv
#include "common.h"
extern "C" void func_@A5@(void* self);
extern "C" void func_@A6@(void* self);
extern "C" void func_@A7@(void* self);
#ifndef DEF_CD_003D7AE0
#define DEF_CD_003D7AE0
struct CD_003D7AE0 { u8 d[0x20]; ~CD_003D7AE0(); };
#endif
#ifndef DEF_CD_000DA130
#define DEF_CD_000DA130
struct CD_000DA130 { u8 d[0x18]; ~CD_000DA130(); };
#endif
#ifndef DEF_W14_SNDMGR
#define DEF_W14_SNDMGR
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002C2510(void* obj);
extern "C" void func_002C2570(void* obj, s32 flags);
extern "C" void func_002C5000(void* impl, s32 handle, s32 a, s32 b);
struct W14SndMgr {
    u8 enabled;
    u8 unk1[3];
    void* impl;
    void Stop(s32 h) {
        if (enabled) {
            if (impl) {
                func_002C5000(impl, h, -1, -1);
            }
        }
    }
};
struct W14SndSlot {
    s32 id;
    s32 handle;
};
#endif
extern W14SndMgr* D_@A1@;
extern s8 D_@A2@;
extern u8 D_@A3@[];
extern u8 D_@A4@[];
static inline W14SndMgr* W14Snd_@SELF@() {
    if (!D_@A1@) {
        if (!D_@A2@) {
            func_002C2510(D_@A3@);
            __register_global_object(D_@A3@, (void*)func_002C2570, D_@A4@);
            D_@A2@ = 1;
        }
        D_@A1@ = (W14SndMgr*)D_@A3@;
    }
    return D_@A1@;
}
struct UnkSndHold_@SELF@ {
    W14SndSlot slots[1];
    W14SndSlot* Find(s32 id) {
        for (int i = 0; i < 1; i++) {
            if (slots[i].id == id) {
                return &slots[i];
            }
        }
        return 0;
    }
    static void StopHandle(s32 h) {
        if (h != -1) {
            W14SndMgr* m = W14Snd_@SELF@();
            if (m) {
                m->Stop(h);
            }
        }
    }
    void StopId(s32 id) {
        W14SndSlot* s = Find(id);
        if (s) {
            StopHandle(s->handle);
            s->handle = -1;
            s->id = -1;
        }
    }
    ~UnkSndHold_@SELF@() { StopId(slots[0].id); }
};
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
#ifndef DEF_CD_001089E0
#define DEF_CD_001089E0
struct CD_001089E0 : UnkP_@SELF@, UnkQ_@SELF@ {
    virtual ~CD_001089E0();
};
#endif
struct C_@A0@ : CD_001089E0 {
    u8 pad0[@N0@ - 0x4C];
    CD_003D7AE0 m0;
#if @N1@ - @N0@ - 0x20 > 0
    u8 pad1[@N1@ - @N0@ - 0x20];
#endif
    CD_000DA130 m1;
#if @N2@ - @N1@ - 0x18 > 0
    u8 pad2[@N2@ - @N1@ - 0x18];
#endif
    UnkSndHold_@SELF@ snd;
    virtual ~C_@A0@();
};
C_@A0@::~C_@A0@() {
    func_@A5@(this);
    func_@A6@(this);
    func_@A7@(this);
}
