#include "common.h"
struct Z_00284480 { u8 c; };
class Alloc_00284480 { public: virtual void v0(); virtual void v1(); virtual void v2();
    virtual char* v3(int, const char*, int); };
struct L_00284480 { void* f0; };
struct Obj_00284480 { char pad[0xC]; L_00284480* fC; };
extern "C" {
extern u8 D_008503A0[];
extern const char D_007CB570[];
void CSDLIB_RCPtrAbs_Construct(void*);
void func_002865A0(void*, void*);
void func_00286560(void*, void*);
void func_002863E0(void*, s8);
void CSDLIB_RCPtrAbs_Construct2(void*, int);
void CsdmRCPtr_Assign(void*, void*);
Alloc_00284480* func_0028DEE0();
void func_00285CA0(void*, void*, void*);
void func_002845D0(Obj_00284480*, void*, void*, void*);
}
struct H_00284480 { void* vt; void* p; };
struct T_00284480 {
    char b[0x10];
    T_00284480(u32* a, u32* b) { func_00285CA0(this, a, b); }
    void* operator new(unsigned int n, const char* f, int l) { return func_0028DEE0()->v3(n, f, l); }
};
static inline void make_00284480(H_00284480* h, Z_00284480 z) {
    u32 a;
    u32 b;
    T_00284480* p = new (D_007CB570, 0x2AB) T_00284480(&a, &b);
    CSDLIB_RCPtrAbs_Construct(h);
    h->vt = D_008503A0;
    func_002865A0(h, p);
    if (h->p) func_002863E0(h->p, (s8)z.c);
}
extern "C" s32 func_00284480(H_00284480* out, Obj_00284480* self, void* arg) {
    if (!self->fC) {
        CSDLIB_RCPtrAbs_Construct(out);
        out->vt = D_008503A0;
        func_00286560(out, 0);
        return;
    }
    H_00284480 loc;
    make_00284480(&loc, Z_00284480());
    func_002845D0(self, self->fC->f0, &loc, arg);
    CSDLIB_RCPtrAbs_Construct(out);
    out->vt = D_008503A0;
    CsdmRCPtr_Assign(out, &loc);
    loc.vt = D_008503A0;
    CSDLIB_RCPtrAbs_Construct2(&loc, 0);
    return 0;
}
