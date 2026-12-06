#include "common.h"
struct Mgr { char pad[8]; int f8; char pad2[8]; };
extern "C" Mgr D_00874C40;
extern "C" Mgr* D_00872CC0;
extern "C" s8 D_00872C34;
extern "C" char D_007FBC38[];
extern "C" char D_007FBC40[];
extern "C" char D_007FBBE0[];
extern "C" char D_007FBE90[];
extern "C" char D_007FBEA0[];
extern "C" char D_007FBEA8[];
extern "C" char D_007FBEB0[];
extern "C" char D_007FBEC0[];
extern "C" char D_007FBED0[];
extern "C" char D_007FBEE0[];
extern "C" char D_00897CC0[];
extern "C" void func_000E16E0();
extern "C" void func_000E1670(void* a);
extern "C" Mgr* func_000E19A0(void* a);
extern "C" void func_00539F80(void* a, void (*b)(), void* c);
extern "C" int func_002173B0(void* a, char* b);
extern "C" void func_00217920(void* a, char* s);
extern "C" void func_00218A70(void* a, char* b, char* c, int d);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
static inline Mgr* get() {
    if (!D_00872CC0) {
        if (!D_00872C34) {
            func_000E1670(&D_00874C40);
            func_00539F80(&D_00874C40, func_000E16E0, D_00897CC0);
            D_00872C34 = 1;
        }
        D_00872CC0 = &D_00874C40;
    }
    return D_00872CC0;
}
struct Q { char pad[0xF0]; char* f0; };
struct Obj { char pad1[0x7C]; int cnt; char pad2[0x108 - 0x80]; Q* p; };
extern "C" void func_0045C520(Obj* self) {
    if (func_000E19A0(get())->f8 & 1) {
        CSDLIB_RCPtr_CSDLIB_CScene a(self->p->f0, D_007FBC38, D_007FBBE0);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
    }
    if (func_002173B0(self->p->f0, D_007FBC38)) {
        CSDLIB_RCPtr_CSDLIB_CScene b(self->p->f0, D_007FBE90, D_007FBC40);
        CSDLIB_RCPtrAbs_Construct2(&b, 0);
        func_00217920(self->p->f0, D_007FBE90);
        char* l1[5] = { D_007FBEA0, D_007FBEA8, D_007FBEB0, D_007FBEC0, 0 };
        char* l2[3] = { D_007FBED0, D_007FBEE0, 0 };
        for (int i = 0; l1[i]; i++) func_00218A70(self->p->f0, D_007FBE90, l1[i], 0);
        for (int i = 0; l2[i]; i++) func_00218A70(self->p->f0, D_007FBE90, l2[i], 1);
        func_00218A70(self->p->f0, D_007FBE90, D_007FBEE0, 2);
        self->cnt++;
    }
}
