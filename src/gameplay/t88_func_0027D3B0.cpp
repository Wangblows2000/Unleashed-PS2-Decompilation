#include "common.h"
class UnkVirt_0027D3B0 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(s32 k);
};
struct S {
    char pad[0x24]; u8 b24; u8 b25; u8 b26; u8 b27;
    char pad2[0x30 - 0x28]; UnkVirt_0027D3B0* x30;
    char pad3[0x3C - 0x34]; u32 n3C; s32* arr40; f32 f44;
    char pad4[0x54 - 0x48]; u32 n54;
};
extern "C" void func_0027D4F0(S* s, s32 a, s32 b);
extern "C" void func_0027D3B0(S* s, s32 a, s32 b) {
    if (a == b) {
        func_0027D4F0(s, a, 1);
        u32 n = ++s->n54;
        if (n >= s->n3C) {
            s->n54 = n - 1;
            s->b24 = 1;
            s->b26 = 1;
            s->b27 = 1;
            s->f44 = 0.2f;
            func_0027D4F0(s, s->arr40[s->n54], 4);
        } else {
            s->x30->v36(0x31);
            func_0027D4F0(s, *(s32*)((s->n54 - 1) * 4 + (u32)s->arr40), 3);
            func_0027D4F0(s, s->arr40[s->n54], 0);
            s->x30->v36(0x12);
        }
    } else {
        func_0027D4F0(s, a, 2);
        func_0027D4F0(s, a, 5);
        s->b24 = 0;
        s->b26 = 1;
        s->b27 = 1;
        s->f44 = 0.2f;
    }
}
