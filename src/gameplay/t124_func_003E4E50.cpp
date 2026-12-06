#include "common.h"
extern "C" {
void func_000E1670(void* p);
void func_00539F80(void* p, void* a, void* b);
void func_000E16E0();
char* func_000E19A0(void* p);
s32 func_00217440(void* p, char* s, char* t);
void* func_00364F90();
u16 func_0036A100(void* p, u32 i);
s32 func_00365570(void* p, u32 i, u32 j);
void func_00445F00(void* self);
s32 func_00681230(char* d, const char* f, ...);
void func_002194A0(void* d, void* s, void* a, void* b, int n);
void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
}
extern u8 D_00874C40[]; extern u8 D_008914A0[];
extern void* D_00872CC0;
extern s8 D_00872C34;
extern char D_007F4DF0[]; extern char D_007F4960[]; extern char D_007F4A60[];
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
struct O {
    char pad0[0x474];
    char m474[0x8FC - 0x474];
    u32 f8FC;
};
static inline bool anyIn(u32 i, u32& out) {
    out = i;
    u16 n = func_0036A100(func_00364F90(), i);
    for (u32 j = 0; j < n; j++) {
        if (func_00365570(func_00364F90(), i, j)) return true;
    }
    return false;
}
extern "C" void func_003E4E50(O* self) {
    u32 cur = self->f8FC;
    if (!D_00872CC0) {
        if (!D_00872C34) {
            func_000E1670(D_00874C40);
            func_00539F80(D_00874C40, (void*)func_000E16E0, D_008914A0);
            D_00872C34 = 1;
        }
        D_00872CC0 = D_00874C40;
    }
    char* s = func_000E19A0(D_00872CC0);
    if (*(u32*)(s + 8) & 0x90) {
        cur++;
        for (u32 i = 0; i < 8; i++) {
            u32 c;
            if (anyIn((cur + i) & 7, c)) { cur = c; break; }
        }
    }
    if (*(u32*)(s + 8) & 0x60) {
        cur--;
        for (u32 i = 0; i < 8; i++) {
            u32 c;
            if (anyIn((cur - i + 8) & 7, c)) { cur = c; break; }
        }
    }
    if (cur != self->f8FC) {
        func_00445F00(self);
        self->f8FC = cur;
        for (u32 i = 0; i < 8; i++) {
            char buf[32];
            func_00681230(buf, D_007F4DF0, i + 1);
            if (i == self->f8FC) {
                if (func_00217440(self->m474, buf, D_007F4960)) {
                    CSDLIB_RCPtr_CSDLIB_CScene a(self->m474, buf, D_007F4A60);
                    CSDLIB_RCPtrAbs_Construct2(&a, 0);
                }
            } else {
                CSDLIB_RCPtr_CSDLIB_CScene a(self->m474, buf, D_007F4960);
                CSDLIB_RCPtrAbs_Construct2(&a, 0);
            }
        }
    }
}
