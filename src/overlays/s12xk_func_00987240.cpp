#include "common.h"
struct E8 { s32 a; s32 b; };
extern "C" E8 D_0099DB54[];
extern "C" void func_0039C140(void*, s32);
class B {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(u32, s32, s32, f32);
};
class O : public B {
public:
    char p0[0x594 - 0x20]; void* u594;
    char p1[0x11A0 - 0x598]; u32 u11A0; s32 p11A4; s32 u11A8; s32 u11AC;
    char p2[0x1248 - 0x11B0]; s32 u1248;
    char p3[0x12F4 - 0x124C]; s32 u12F4;
};
static inline void setanim(O* s, u32 a, s32 b, s32 c, f32 f) {
    if (a < 0x35) {
        s->u1248 = 0;
        s->u11A0 = a;
        s->u11A8 = c;
        if (s->u11A8) func_0039C140(s->u594, D_0099DB54[a].a);
        else func_0039C140(s->u594, 0);
        s->v26(a, b, 0, f);
    }
}
extern "C" void func_00987240(O* s) {
    setanim(s, 0x20, 0, 1, 0.2f);
    s->u11AC = 1;
    s->u12F4 = 0;
}
