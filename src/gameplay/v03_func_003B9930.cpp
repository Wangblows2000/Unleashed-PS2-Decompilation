#include "common.h"
extern "C" void func_002194A0(void* d, void* s, const char* a, const char* b, s32 n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, s32 f);
struct Bs { Bs(void* s, const char* a, const char* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, const char* a, const char* b) : Bs(s, a, b) {} virtual void v0(); char pad[4]; };
struct R { char p0[8]; u32 f8; };
struct S {
    char p0[0x3A8];
    char f3A8[0xD24 - 0x3A8];
    s32 fD24;
    char pD28[5];
    u8 bD2D;
};
extern "C" {
void func_000E1670(void* p);
void func_000E16E0();
void func_00539F80(void* o, void (*d)(), void* e);
R* func_000E19A0(void* p);
void func_004458D0(S* s);
void func_00445A00(S* s);
void func_002C5C30(s32 a, s32 b, s32 c, s32 d);
void func_003B94B0(S* s);
extern void* D_00872CC0;
extern s8 D_00872C34;
extern char D_00874C40[];
extern char D_00890FC0[];
extern char D_007F1AE0[];
extern char D_007F1AD0[];
extern char D_007F1970[];
extern char D_007F1880[];
extern char D_007F1968[];
}
static inline void* instA() {
    if (D_00872CC0 == 0) {
        if (!D_00872C34) {
            func_000E1670(D_00874C40);
            func_00539F80(D_00874C40, func_000E16E0, D_00890FC0);
            D_00872C34 = 1;
        }
        D_00872CC0 = D_00874C40;
    }
    return D_00872CC0;
}
extern "C" void func_003B9930(S* s) {
    if (s->bD2D) return;
    u32 fl = func_000E19A0(instA())->f8;
    if (fl & 0xC0) {
        s->fD24++;
        s->fD24 = s->fD24 % 2;
        const char* names[3] = { D_007F1AE0, D_007F1AD0, 0 };
        const char* nm;
        for (s32 j = 0; (nm = names[j]) != 0; j++) {
            if (j == s->fD24) {
                CSDLIB_RCPtr_CSDLIB_CScene a(s->f3A8, nm, D_007F1970);
                CSDLIB_RCPtrAbs_Construct2(&a, 0);
            } else {
                CSDLIB_RCPtr_CSDLIB_CScene b(s->f3A8, nm, D_007F1880);
                CSDLIB_RCPtrAbs_Construct2(&b, 0);
            }
        }
        func_004458D0(s);
    } else if (fl & 1) {
        const char* names[3] = { D_007F1AE0, D_007F1AD0, 0 };
        CSDLIB_RCPtr_CSDLIB_CScene a(s->f3A8, names[s->fD24], D_007F1968);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
        s->bD2D = 1;
        func_00445A00(s);
    } else if (fl & 2) {
        func_002C5C30(0x2203A9, 0x10, 1, 0);
        if (s->fD24 != 0) {
            func_003B94B0(s);
        } else {
            s->fD24 = 1;
            const char* names[3] = { D_007F1AE0, D_007F1AD0, 0 };
            const char* nm;
            for (s32 j = 0; (nm = names[j]) != 0; j++) {
                if (j == s->fD24) {
                    CSDLIB_RCPtr_CSDLIB_CScene a(s->f3A8, nm, D_007F1970);
                    CSDLIB_RCPtrAbs_Construct2(&a, 0);
                } else {
                    CSDLIB_RCPtr_CSDLIB_CScene b(s->f3A8, nm, D_007F1880);
                    CSDLIB_RCPtrAbs_Construct2(&b, 0);
                }
            }
        }
    }
}
