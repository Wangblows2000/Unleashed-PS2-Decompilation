#include "common.h"
class VObj {
public:
    char pad[8];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual s32 v8(s32 a);
    virtual s32 v9(s32 a);
    virtual void v10();
    virtual void v11(s32 a);
    virtual s32 v12(s32 a, s32 b);
    virtual s32 v13(s32 a, s32 b);
    virtual void v14(); virtual void v15(s32 a, s32 b); virtual void v16(); virtual void v17(); virtual void v18();
    virtual void v19(); virtual void v20(); virtual void v21();
    virtual void v22(s32 a, s32 b, s32 c);
    virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26();
};
struct Mid { char pad[0x1A8]; VObj* o; };
struct Sing { char pad[8]; Mid* m; };
extern "C" Sing* D_00873264;
extern "C" s8 D_00872C2C;
extern "C" char D_00874A00[];
extern "C" void func_002C2510(void* p);
extern "C" void func_00539F80(void* p, void* f, void* g);
extern "C" void func_002C2570();
extern "C" char D_00885A90[];
static inline Sing* getSing() {
    if (D_00873264 == 0) {
        if (D_00872C2C == 0) {
            func_002C2510(D_00874A00);
            func_00539F80(D_00874A00, (void*)func_002C2570, D_00885A90);
            D_00872C2C = 1;
        }
        D_00873264 = (Sing*)D_00874A00;
    }
    return D_00873264;
}
extern "C" void TObject_Construct(void* p);
extern "C" void func_000E5580(void* p, s32 a);
extern "C" void func_002C6BC0(void* p);
extern "C" char D_00852DB0[];
struct O6AD0 { char pad[4]; u16 h4; char p2[0x16]; void* vt1C; s32 w20; s32 w24; };
extern "C" O6AD0* TObjVOICE_Construct(O6AD0* t, s32 a1, s32 a2) {
    TObject_Construct(t);
    t->vt1C = D_00852DB0;
    func_000E5580(t, 0);
    t->w24 = a2;
    VObj* o = getSing()->m->o;
    if (!o) return t;
    if (!o->v9(a2)) {
        t->h4 |= 1;
        return t;
    }
    func_002C6BC0(t);
    return t;
}
/* TObjVOICE_Construct was func_002C6AD0 (address 0x002C6AD0); evidence: analysis/naming/names.csv */
