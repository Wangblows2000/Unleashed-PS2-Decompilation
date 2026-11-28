#include "common.h"
struct G { s32 a; s32 b; u8 c; };
struct OB { u8 u0[0x1C]; };
struct O : OB {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual s32 v28();
    u8 pad[0x520 - 0x20 - 0]; u8 u520[0x10]; u8 p2[0xBC0 - 0x530]; s32 uBC0;
};
extern "C" s32 func_002C5D30(s32, const void*, f32, s32, s32);
extern "C" s32 func_002C5C30(s32, s32, s32, s32);
extern "C" void func_00990AC0(void*);
extern G D_0099EBE8[];
extern "C" void func_0098BE50(O* s) {
    if (s->v28()) {
        G* g = D_0099EBE8;
        if (g != 0) {
            if (g->c) func_002C5D30(g->a, s->u520, 500.0f, 0, 0);
            else func_002C5C30(g->b, 0, 0, 0);
        }
        func_00990AC0(s);
        s->uBC0 = 1;
    }
}
