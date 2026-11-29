#include "common.h"
struct C_0086DC28;
extern "C" void func_001F9760(C_0086DC28*, const C_0086DC28*);
struct C_0086DC28 {
    f32 x; f32 y; f32 z;
    C_0086DC28(const C_0086DC28& o) { func_001F9760(this, &o); }
    virtual ~C_0086DC28() {}
};
struct Snd { u8 on; void* dev; };
struct W { u8 p[0x10]; C_0086DC28 u10; };
struct P { u8 p[0x994]; W* u994; };
struct H { s32 id; s32 cue; s32 kind; };
extern "C" u8 D_0099FDB0[];
extern "C" u8 D_0099FD98[];
extern s8 D_008743D0;
extern Snd* D_00873264;
extern "C" void func_002C2510(void*);
extern "C" void func_002C2570(void*, s32);
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void func_002C5000(void*, s32, s32, s32);
extern "C" void func_002C50D0(void*, s32, C_0086DC28*);
extern "C" s32 func_002C5D30(s32, C_0086DC28*, s32, s32, f32);
extern "C" s32 func_002C5C30(s32, s32, s32, s32);
static inline Snd* inst() {
    if (D_00873264 == 0) {
        if (D_008743D0 == 0) {
            func_002C2510(D_0099FDB0);
            func_00539F80(D_0099FDB0, (void*)func_002C2570, D_0099FD98);
            D_008743D0 = 1;
        }
        D_00873264 = (Snd*)D_0099FDB0;
    }
    return D_00873264;
}
extern "C" void func_00988E30(P* o, H* h, s32 mode, s32 keep) {
    if (mode == 2) {
        s32 id = h->id;
        if (id != -1) {
            Snd* m = inst();
            if (m != 0 && m->on != 0 && m->dev != 0) func_002C5000(m->dev, id, -1, -1);
            h->id = -1;
            return;
        }
    }
    C_0086DC28 pos(o->u994->u10);
    if (mode == 0 && h->id == -1) {
        if (h->kind == 1) {
            if (keep) h->id = func_002C5D30(h->cue, &pos, 0, 0, 500.0f);
            else func_002C5D30(h->cue, &pos, 0, 0, 500.0f);
        } else if (h->kind == 0) {
            if (keep) h->id = func_002C5C30(h->cue, 0, 0, 0);
            else func_002C5C30(h->cue, 0, 0, 0);
        }
    } else if (mode == 1) {
        s32 id = h->id;
        if (id != -1) {
            Snd* m = inst();
            if (m != 0 && m->on != 0 && m->dev != 0) func_002C50D0(m->dev, id, &pos);
        }
    }
}
