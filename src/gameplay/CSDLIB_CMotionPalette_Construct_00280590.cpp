#include "common.h"
extern "C" u8 D_00851ED0[];
extern "C" u8 D_00851EC0[];
extern "C" u8 D_0084A130[];
extern "C" char D_007CB150[];
extern "C" void CSDLIB_RCPtrAbs_Construct(void* p);
extern "C" void func_002865A0(void* p, void* a);
extern "C" void func_00286560(void* p, int a);
extern "C" void* func_0028DF60(void* a);
extern "C" void* func_0028DEF0(void* a, const char* s, int n);
extern "C" void func_00280550();
struct Fn_00280590 { void* f; Fn_00280590(void* x) : f(x) {} Fn_00280590(const Fn_00280590& o) : f(o.f) {} };
extern "C" void func_002863F0(void* p, Fn_00280590 f);
extern "C" void func_0028DFC0(void* p, void* a, void* b);
static inline void initm_00280590(void** m) {
    CSDLIB_RCPtrAbs_Construct(m);
    *m = D_0084A130;
    func_002865A0(m, 0);
    func_00286560(m, 0);
}
struct S_00280590 { void* vt; void* vt4; void* p8; void* pC; };
extern "C" S_00280590* CSDLIB_CMotionPalette_Construct(S_00280590* self, void* a, void* b) {
    void** m = &self->vt4;
    self->vt = D_00851ED0;
    CSDLIB_RCPtrAbs_Construct(m);
    *m = D_0084A130;
    func_002865A0(m, 0);
    func_00286560(m, 0);
    self->pC = 0;
    self->vt = D_00851EC0;
    self->pC = func_0028DEF0(func_0028DF60(a), D_007CB150, 0x37);
    Fn_00280590 fn((void*)func_00280550);
    func_002865A0(&self->vt4, self->pC);
    if (self->p8) func_002863F0(self->p8, fn);
    func_0028DFC0(self->pC, a, b);
    return self;
}
/* CSDLIB_CMotionPalette_Construct was func_00280590 (address 0x00280590); evidence: analysis/naming/names.csv */
