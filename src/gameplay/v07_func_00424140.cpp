#include "common.h"
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" void func_000E1670(void*);
extern "C" void func_000E16E0(void*, s32);
extern "C" void func_002C2510(void*);
extern "C" void func_002C2570(void*, s32);
struct M { u8 b0; u8 p[3]; s32 w4; };
extern "C" char* D_00872CC0;
extern "C" s8 D_00872C34;
extern "C" u8 D_00874C40[];
extern "C" u8 D_00897790[];
extern M* D_00873264;
extern s8 D_00872C2C;
extern u8 D_00874A00[];
extern u8 D_008977C0[];
extern "C" char D_007F8700[], D_007F8748[], D_007F8750[], D_007F8720[], D_007F8730[];
extern "C" char* func_000E19A0(char*);
extern "C" u32 func_000E1950(char*, int);
extern "C" int func_00217440(void*, const char*, const char*);
extern "C" void func_002194A0(void* d, void* a, const char* b, const char* c, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void func_002C4FC0(s32, s32, int, int, int, int);
extern "C" void func_002C5C30(s32, int, int, int);
struct Bs { Bs(void* a, const char* b, const char* c) { func_002194A0(this, a, b, c, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* a, const char* b, const char* c) : Bs(a, b, c) {} virtual void v0(); char pad[0x4]; };
static inline char* instA() {
    if (!D_00872CC0) {
        if (!D_00872C34) {
            func_000E1670(D_00874C40);
            __register_global_object(D_00874C40, (void*)func_000E16E0, D_00897790);
            D_00872C34 = 1;
        }
        D_00872CC0 = (char*)D_00874C40;
    }
    return D_00872CC0;
}
struct S { char p0[4]; u8 x4; char p1[3]; s32 x8; char p2[0x18 - 0xC]; char* x18; };
static inline void sel(S* self, const char* s) {
    const char* u[] = { D_007F8748, D_007F8750, 0 };
    const char* a;
    for (int m = 0; (a = u[m]) != 0; m++) {
        if (func_00217440(*(void**)(self->x18 + 0x68), s, a)) return;
    }
    CSDLIB_RCPtr_CSDLIB_CScene o(*(void**)(self->x18 + 0x68), s, u[0]);
    CSDLIB_RCPtrAbs_Construct2(&o, 0);
}
extern "C" void func_00424140(S* self)
{
    s32 n = self->x8;
    if (self->x4 & 1) return;
    u32 f = *(u32*)(func_000E19A0(instA()) + 8);
    if ((f & 0x40) || (f & 0x80)) n = (n + 1) % 2;
    if (self->x8 == n) return;
    self->x8 = n;
    const char* t[] = { D_007F8720, D_007F8730, 0 };
    int k;
    const char* s;
    for (k = 0; (s = t[k]) != 0; k++) {
        if (k == n) {
            sel(self, s);
        } else {
            CSDLIB_RCPtr_CSDLIB_CScene o(*(void**)(self->x18 + 0x68), s, D_007F8700);
            CSDLIB_RCPtrAbs_Construct2(&o, 0);
        }
    }
    if (func_000E1950(instA(), 0) & 7) {
        if (!D_00873264) {
            if (!D_00872C2C) {
                func_002C2510(D_00874A00);
                __register_global_object(D_00874A00, (void*)func_002C2570, D_008977C0);
                D_00872C2C = 1;
            }
            D_00873264 = (M*)D_00874A00;
        }
        M* m = D_00873264;
        if (m != 0 && m->b0 != 0 && m->w4 != 0) func_002C4FC0(m->w4, 0x904A9, 100, 0, 1, 1);
    } else {
        func_002C5C30(0x904A9, 0x10, 1, 0);
    }
}
