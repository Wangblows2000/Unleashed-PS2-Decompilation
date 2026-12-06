// near miss: 59/61 rows, lw a0 vs lwc1 f12 order swapped before func_0025B4D0
#include "common.h"

struct Pad_0025BFF0 {
    u8 pad[8];
    u32 trig;
    u32 held;
};

struct S_0025BFF0 {
    u8 pad[0xC];
    void* snd;
};

extern "C" s32 D_008730DC;
extern "C" f32 D_00871358;
extern "C" void* func_000E5A40(void);
extern "C" void func_000E1C00(void*);
extern "C" Pad_0025BFF0* func_000E1830(void*, s32);
extern "C" void func_0025B4D0(void*, f32);
extern "C" f32 func_0025B510(void*);
extern "C" void func_0025C0F0(S_0025BFF0*, Pad_0025BFF0*);
extern "C" void func_0025C120(S_0025BFF0*, Pad_0025BFF0*);
extern "C" void func_0025C1B0(S_0025BFF0*, Pad_0025BFF0*);
extern "C" void func_0025C2F0(S_0025BFF0*, Pad_0025BFF0*);

static inline void Resume_0025BFF0(f32 v, void* h) {
    D_008730DC = 0;
    func_0025B4D0(h, v);
}

static inline f32 Pause_0025BFF0(void* h) {
    D_008730DC = 1;
    return func_0025B510(h);
}

static inline void Mute_0025BFF0(void* h, f32 v) {
    D_00871358 = v;
    func_0025B4D0(h, 0.0f);
}

extern "C" void func_0025BFF0(S_0025BFF0* s) {
    func_000E1C00(func_000E5A40());
    Pad_0025BFF0* p = func_000E1830(func_000E5A40(), 0);
    if ((p->held & 4) && D_008730DC == 1) {
        Resume_0025BFF0(D_00871358, s->snd);
        D_00871358 = 1.0f;
    }
    if (p->trig & 4) {
        Mute_0025BFF0(s->snd, Pause_0025BFF0(s->snd));
    }
    if (D_008730DC == 0) {
        func_0025C120(s, p);
        func_0025C1B0(s, p);
        func_0025C0F0(s, p);
    } else {
        func_0025C2F0(s, p);
    }
}
