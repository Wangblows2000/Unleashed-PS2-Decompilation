#include "common.h"
extern "C" s32 func_002C5D30(s32 id, void* p, s32 a, s32 b, f32 f);
extern "C" s32 func_002C5C30(s32 id, s32 a, s32 b, s32 c);
struct Snd { s32 id3d; s32 id2d; u8 is3d; };
extern Snd D_0099EB10[];
extern Snd D_0099EB1C[];
static inline void T16Play(Snd* q, void* pos) {
    Snd* p = q;
    if (p != 0) {
        if (p->is3d) {
            func_002C5D30(p->id3d, pos, 0, 0, 500.0f);
        } else {
            func_002C5C30(p->id2d, 0, 0, 0);
        }
    }
}
extern "C" u32 func_00680488();
extern "C" void func_0098E5D0(void* s, s32 a, s32 b, s32 c, f32 d);
struct P594 { u8 p[0x110]; f32 f110; u8 p2[0x128 - 0x114]; u32 u128; };
struct O {
    char p0[0x520]; u8 u520[0x10]; char p1[0x594 - 0x530]; P594* p594;
    char p2[0xA04 - 0x598]; s32 ua04; char p3[0xA60 - 0xA08]; f32 ua60; f32 ua64; f32 ua68; char p3b[0xA88 - 0xA6C]; u32 ua88;
    u8 p4[0xBB0 - 0xA8C]; u32 ubb0; s32 ubb4; f32 ubb8; s32 ubbc; s32 ubc0; s32 ubc4; s32 ubc8;
    char p5[0x1104 - 0xBCC]; s32 u1104; u32 u1108;
};
static inline void T16Pick(O* s) {
    s32 tbl[2] = { 0xD, 0xC };
    s->ubb0 = (func_00680488() & 7) >> 2;
    if (s->ubb0 == 1) {
        if (s->ua60 <= s->ua68) s->ubb0 = 0;
    } else if (s->ubb0 == 0) {
        if (s->ua60 >= s->ua64) s->ubb0 = 1;
    }
    func_0098E5D0(s, tbl[s->ubb0], 1, 0, 1.0f);
    s->ubb4 = 1;
    s->ubb8 = (f32)((s32)func_00680488() % 5);
    s->ubc4 = 0;
}
extern "C" void func_0098B360(O* s) {
    P594* p = s->p594;
    u32 cnt = p->u128;
    if (p->f110 >= 12.0f && s->u1104 == 0) {
        if (s->ua04 == 6) {
            T16Play(D_0099EB1C, s->u520);
        } else {
            T16Play(D_0099EB10, s->u520);
        }
        s->u1104++;
    } else if (s->u1108 < cnt) {
        s->u1104 = 0;
    }
    if (s->ubc8) {
        if (s->u1108 < cnt) s->ubc4 = 1;
    } else if ((f32)cnt >= s->ubb8) {
        T16Pick(s);
    }
}
