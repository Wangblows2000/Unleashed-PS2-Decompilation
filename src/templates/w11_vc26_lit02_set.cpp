// Family template: this->vslot26(0.2f, @N0@, @N1@, 0) (vptr at +0x1C, slot = (0x70 - 8) / 4), then stores the
// word @N3@ at this + @N2@. Boss-overlay state-change helpers (e.g. MORAY 0x00988520). Interpretation TENTATIVE.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W11_VC26
#define DEF_W11_VC26
struct W11Vc26 {
    u8 unk0[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25();
    virtual void v26(f32 t, s32 a, s32 b, s32 c);
    virtual void v27();
    virtual s32 v28();
};
#endif
extern "C" void func_@SELF@(W11Vc26* s) {
    s->v26(0.2f, @N0@, @N1@, 0);
    *(s32*)((u8*)s + @N2@) = @N3@;
}
