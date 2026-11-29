#include "common.h"
struct M10 { char b[16]; } __attribute__((aligned(16)));
class UnkVirt_0049F740 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33();
    virtual void v34();
    virtual void v35(void* a); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44();
    virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48();
    virtual void v49(); virtual void v50(); virtual void v51(); virtual void v52(); virtual void v53(); virtual void v54();
    virtual u32 v55();
    char pad[0x14D4 - 4];
    s32 f14d4;
};
extern "C" void func_001DA140(void* o, u32 n);
extern "C" void func_001DA840(void* o, s32 n);
extern "C" void func_000DCC90(void* d, void* s);
extern "C" void func_000D2760(void* d, s32 f);
extern char D_00801AA0[];
extern "C" void func_0049F740(UnkVirt_0049F740* self) {
    M10 loc;
    self->f14d4 = 1;
    u32 s0 = self->v55();
    func_001DA140(self, (s0 >= 10) ? 10 : s0);
    func_001DA840(self, -(s32)s0);
    self->v48();
    func_000DCC90(&loc, D_00801AA0);
    self->v35(&loc);
    func_000D2760(&loc, -1);
}
