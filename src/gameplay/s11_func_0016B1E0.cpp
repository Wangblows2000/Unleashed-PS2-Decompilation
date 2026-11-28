#include "common.h"
struct Ent { char pad[0x10]; s32 a; s32 b; };
class UnkVirt_0016B1E0 { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual Ent* v33(); };
extern "C" void* func_0016C030();
extern "C" s32 func_0016EEE0(void* p);
extern "C" void func_0016B1E0(UnkVirt_0016B1E0* self, s32* a, s32* b) {
    *a = 0;
    *b = 0;
    if (func_0016EEE0(func_0016C030()) == 0) {
        self->v27();
        Ent* e = self->v33();
        if (e) {
            *a = e->a;
            *b = e->b;
        }
    }
}
