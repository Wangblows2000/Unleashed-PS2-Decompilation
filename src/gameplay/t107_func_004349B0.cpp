#include "common.h"
extern "C" void func_00434E50(void* self);
extern "C" void func_00434D90(void* self);
extern s32 D_008736A4;
extern u8 D_00897990[];
extern u8 D_008736A0;
extern "C" void func_000FAF80(void* p);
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
extern W14SndMgr* D_00873264;
extern s8 D_00872C2C;
extern u8 D_00874A00[];
extern u8 D_008979B0[];
static inline W14SndMgr* W14Snd_004349B0() {
    if (!D_00873264) {
        if (!D_00872C2C) {
            func_002C2510(D_00874A00);
            __register_global_object(D_00874A00, (void*)func_002C2570, D_008979B0);
            D_00872C2C = 1;
        }
        D_00873264 = (W14SndMgr*)D_00874A00;
    }
    return D_00873264;
}
struct UnkSndHold_004349B0 {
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
            W14SndMgr* m = W14Snd_004349B0();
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
    ~UnkSndHold_004349B0() { StopId(slots[0].id); }
};
#ifndef DEF_CD_003D7AE0
#define DEF_CD_003D7AE0
struct CD_003D7AE0 { u8 d[0x20]; ~CD_003D7AE0(); };
#endif
#ifndef DEF_CD_000DA130
#define DEF_CD_000DA130
struct CD_000DA130 { u8 d[4]; ~CD_000DA130(); };
#endif
struct UnkP_004349B0 {
    u8 unk0[0x1C];
    virtual ~UnkP_004349B0();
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
struct UnkQ_004349B0 {
    virtual ~UnkQ_004349B0();
};
#ifndef DEF_CD_001089E0
#define DEF_CD_001089E0
struct CD_001089E0 : UnkP_004349B0, UnkQ_004349B0 {
    virtual ~CD_001089E0();
};
#endif
struct GimSonicIvy : CD_001089E0 {
    u8 pad0[0x170 - 0x4C];
    u8 flag;
#if 0x1A8 - (0x170 + 1) > 0
    u8 pad1[0x1A8 - (0x170 + 1)];
#endif
    CD_003D7AE0 m0[5];
    CD_000DA130 m1;
#if 0x280 - (0x248 + 4) > 0
    u8 pad3[0x280 - (0x248 + 4)];
#endif
    UnkSndHold_004349B0 m2;
    virtual ~GimSonicIvy();
};
GimSonicIvy::~GimSonicIvy() {
    func_00434E50(this);
    func_00434D90(this);
    if (flag) {
        if (D_008736A4 > 0) {
            if (--D_008736A4 == 0) {
                func_000FAF80(D_00897990);
                D_008736A0 = 0;
            }
            flag = 0;
        }
    }
}
