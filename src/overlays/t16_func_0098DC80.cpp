#include "common.h"
extern "C" s32 func_002C5D30(s32 id, void* p, s32 a, s32 b, f32 f);
extern "C" s32 func_002C5C30(s32 id, s32 a, s32 b, s32 c);
struct Snd { s32 id3d; s32 id2d; u8 is3d; };
extern Snd D_0099EB34[];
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
extern "C" void func_0098DE80(void* s, s32 id);
extern "C" void func_00991190(void* s);
extern "C" s32 func_0039CC40(void* p);
extern "C" void func_0098E5D0(void* s, s32 a, s32 b, s32 c, f32 d);
extern "C" void func_00417580(void* s);
extern "C" void func_00990C80(void* s, f32 k);
extern "C" void func_0023B100(void* s, s32 a, s32 b, s32 c);
extern "C" void func_00990960(void* s, s32 a);
struct P594 { u8 p[0x110]; f32 f110; };
class B {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual s32 v28();
};
class O : public B {
public:
    char p0[0x4B0 - 0x20]; u8 u4b0[0x520 - 0x4B0]; u8 u520[0x594 - 0x520]; P594* p594;
    char p1[0x5A0 - 0x598]; u8 u5a0[0xA98 - 0x5A0]; s32 ua98; s32 ua9c; char p2[0xBBC - 0xAA0]; s32 ubbc;
    char p3[0x10D0 - 0xBC0]; void* u10d0; char p4[0x10F0 - 0x10D4]; s32 u10f0;
    char p5[0x1104 - 0x10F4]; s32 u1104;
};
extern "C" void func_0098DC80(O* s) {
    f32 d = s->p594->f110;
    if (d >= 30.0f && s->u1104 == 0) {
        func_0098DE80(s, 0x82);
        s->u1104++;
    }
    if (d >= 56.0f && s->u1104 == 0) {
        func_00991190(s);
        s->u1104++;
    }
    if (s->v28()) {
        s32 x = func_0039CC40(s->p594);
        s->p594 = (P594*)s->u5a0;
        s->u10d0 = s->u4b0;
        func_0098E5D0(s, x, 0, 0, 1.0f);
        func_00417580(s);
        func_00990C80(s, 5.0f);
        func_0023B100(s, 1, s->ua98, 0);
        func_0023B100(s, 1, s->ua9c, 0);
        func_00990960(s, 0x84);
        s->u10f0 = T16Play(D_0099EB34, s->u520);
        func_0098E5D0(s, 0x12, 0, 0, 1.0f);
        s->ubbc = 2;
    }
}
