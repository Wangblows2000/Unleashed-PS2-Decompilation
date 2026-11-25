#include "common.h"
struct T { u8 p0[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual s32 v28(); u8 p1[0x11B0 - 0x20]; s32 unk11B0; u8 p2[0x128C - 0x11B4]; s32 unk128C; };
extern "C" void func_0098A430(T* s) {
    if (s->v28()) {
        s->unk128C = 0;
        s->unk11B0 = 1;
    }
}
