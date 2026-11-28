#include "common.h"
class UnkVirt_00417870 { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual f32 v32(); virtual f32 v33(); };
extern "C" u8 func_00278710();
struct S : UnkVirt_00417870 { char pad2[0x590 - 0x20]; int f; };
extern "C" u8 func_00417870(S* s) {
    if (s->f) {
        f32 a = s->v32();
        f32 b = s->v33();
        int r = 1; if (a < b - 1.0f) r = 0; return r & 0xFF;
    }
    return func_00278710();
}
