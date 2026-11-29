#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002AF3C0(void* obj);
extern "C" void func_002AF400(void* obj, s32 flags);
extern "C" s32 func_002AF780(void* mgr, s32 id, void* m, s32 a, s32 b);
extern void* D_00873234;
extern s8 D_008742D4;
extern u8 D_0099FE70[];
extern u8 D_009A0140[];
static inline void* T16Mgr() {
    if (!D_00873234) {
        if (!D_008742D4) {
            func_002AF3C0(D_0099FE70);
            __register_global_object(D_0099FE70, (void*)func_002AF400, D_009A0140);
            D_008742D4 = 1;
        }
        D_00873234 = D_0099FE70;
    }
    return D_00873234;
}
extern "C" s32 func_002C5D30(s32 id, void* p, s32 a, s32 b, f32 f);
extern "C" s32 func_002C5C30(s32 id, s32 a, s32 b, s32 c);
struct Snd { s32 id3d; s32 id2d; u8 is3d; };
extern Snd D_0099EB94[];
extern Snd D_0099EBA0[];
extern Snd D_0099EBAC[];
static inline s32 T16Play(Snd* q, void* pos) {
    Snd* p = q;
    if (p != 0) {
        if (p->is3d) {
            return func_002C5D30(p->id3d, pos, 0, 0, 500.0f);
        } else {
            return func_002C5C30(p->id2d, 0, 0, 0);
        }
    }
    return -1;
}
extern "C" void func_001FA490(void* d, const void* s);
struct M { u8 b[0x40]; M(const M& o) { func_001FA490(this, &o); } };
extern "C" void func_001FA090(M* m, f32 x, f32 y, f32 z);
struct O {
    u8 p0[0x4D0]; M u4d0; u8 p0b[0x10]; u8 u520[0xC54 - 0x520]; s32 uc54;
    u8 p1[0x10F4 - 0xC58]; s32 u10f4; s32 u10f8; s32 u10fc;
};
extern "C" void func_0098DE80(O* s, s32 id) {
    M m(s->u4d0);
    func_001FA090(&m, 2.5f, 2.5f, 2.5f);
    s->uc54 = func_002AF780(T16Mgr(), id, &m, 0, 1);
    s->u10f4 = T16Play(D_0099EB94, s->u520);
    s->u10f8 = T16Play(D_0099EBA0, s->u520);
    s->u10fc = T16Play(D_0099EBAC, s->u520);
}
