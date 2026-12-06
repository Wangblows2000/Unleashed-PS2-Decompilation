#include "common.h"
extern "C" char D_007F4C58[];
extern "C" char D_007F4C68[];
extern "C" char D_007F4A60[];
extern "C" char D_007F4960[];
extern "C" char D_007F4BF0[];
extern "C" void func_002194A0(void* d, void* s, const char* a, const char* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, const char* a, const char* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, const char* a, const char* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
struct Obj {
    char pad[0x4FC]; char m4FC[0x920 - 0x4FC]; s32 n920; s32 n924; u8 b928;
    void set(u8 v) { b928 = v; if (b928) n924++; else n924--; }
};
struct Flags { char pad[8]; s32 n8; };
extern "C" s32 func_00217440(void* p, const char* a, const char* b);
extern "C" Flags* func_000E19A0(void* p);
extern "C" void func_00445DB0(Obj* p);
extern "C" void func_003E2F70(Obj* p);
extern "C" void func_00445C80(Obj* p);
extern "C" void func_000E1670(void*);
extern "C" void func_000E16E0(void*, s32);
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void* D_00872CC0;
extern s8 D_00872C34;
extern u8 D_00874C40[];
extern u8 D_008914A0[];
static inline void* Mgr() {
    if (!D_00872CC0) {
        if (!D_00872C34) {
            func_000E1670(D_00874C40);
            __register_global_object(D_00874C40, (void*)func_000E16E0, D_008914A0);
            D_00872C34 = 1;
        }
        D_00872CC0 = D_00874C40;
    }
    return D_00872CC0;
}
extern "C" void func_003E30C0(Obj* self) {
    if (self->n920 == 0) {
        if (!func_00217440(self->m4FC, D_007F4C58, D_007F4A60)) {
            CSDLIB_RCPtr_CSDLIB_CScene c(self->m4FC, D_007F4C58, D_007F4A60);
            CSDLIB_RCPtrAbs_Construct2(&c, 0);
        }
    } else {
        CSDLIB_RCPtr_CSDLIB_CScene c(self->m4FC, D_007F4C58, D_007F4960);
        CSDLIB_RCPtrAbs_Construct2(&c, 0);
    }
    if (self->n920 == 1) {
        if (!func_00217440(self->m4FC, D_007F4C68, D_007F4A60)) {
            CSDLIB_RCPtr_CSDLIB_CScene c(self->m4FC, D_007F4C68, D_007F4A60);
            CSDLIB_RCPtrAbs_Construct2(&c, 0);
        }
    } else {
        CSDLIB_RCPtr_CSDLIB_CScene c(self->m4FC, D_007F4C68, D_007F4960);
        CSDLIB_RCPtrAbs_Construct2(&c, 0);
    }
    Flags* m = func_000E19A0(Mgr());
    if ((m->n8 & 2) || (self->n920 == 0 && (m->n8 & 1))) {
        func_00445DB0(self);
        func_003E2F70(self);
        self->set(0);
    }
    if (m->n8 & 1) {
        if (self->n920 == 1) {
            func_00445C80(self);
            CSDLIB_RCPtr_CSDLIB_CScene c(self->m4FC, D_007F4C68, D_007F4BF0);
            CSDLIB_RCPtrAbs_Construct2(&c, 0);
            self->set(1);
        }
    }
}
