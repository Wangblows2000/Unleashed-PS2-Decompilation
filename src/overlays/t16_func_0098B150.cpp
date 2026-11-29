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
extern "C" void func_00988B50(void* s);
extern "C" void func_0098B280(void* s);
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
    char p0[0x520 - 0x20]; u8 u520[0x10]; char p1[0x594 - 0x530]; P594* p594;
    char p2[0xA04 - 0x598]; s32 ua04; char p3[0x1104 - 0xA08]; s32 u1104;
};
extern "C" void func_0098B150(O* s) {
    if (s->p594->f110 >= 19.0f && s->u1104 == 0) {
        if (s->ua04 == 6) {
            T16Play(D_0099EB1C, s->u520);
        } else {
            T16Play(D_0099EB10, s->u520);
        }
        s->u1104++;
    }
    func_00988B50(s);
    if (s->v28()) func_0098B280(s);
}
