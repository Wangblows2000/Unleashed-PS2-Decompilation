#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_002C2510(void*);
extern "C" void func_002C2570(void*, s32);
extern "C" s32 func_002C5000(s32, s32, s32, s32);
struct M { u8 b0; u8 p[3]; s32 w4; };
extern M* D_00873264;
extern s8 D_00872C2C;
extern u8 D_00874A00[];
extern u8 D_00880130[];
struct Ent { s32 a; s32 b; s32 id; u8 f; };
class B { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(s32 a); };
class X : public B { public: char pad[0x6CC - 4]; s32* ents; };
extern "C" void func_00191190(X* x, s32 idx, f32 f) {
    s32* e = x->ents + idx;
    s32 id = *e;
    if (id != -1) {
        if (f == 0.0f) {
            if (!D_00873264) {
                if (!D_00872C2C) {
                    func_002C2510(D_00874A00);
                    __register_global_object(D_00874A00, (void*)func_002C2570, D_00880130);
                    D_00872C2C = 1;
                }
                D_00873264 = (M*)D_00874A00;
            }
            M* m = D_00873264;
            if (m != 0 && m->b0 != 0 && m->w4 != 0) func_002C5000(m->w4, id, -1, -1);
        } else {
            x->v39(id);
        }
    }
    *e = -1;
}
