#include "common.h"
extern "C" {
s32 func_00119AD0(void*);
void sq_getstring(void*, s32, s32*);
void func_00216FD0(void*, void*, s32, s32);
void func_002194A0(void*, void*, s32, s32, s32);

s32 func_00100740(void*, const char*);
s32 sq_throwerror(void*, const char*);
extern char D_007C54D8[]; extern char D_007C54E0[]; extern char D_007C54F0[]; extern char D_007C5500[];
extern char D_007C5510[]; extern char D_007C5528[]; extern char D_007C5538[]; extern char D_007C5540[];
extern char D_007C5550[]; extern char D_007C5580[];
}
struct CO_000DCC90_000D2760 { char pad[0xC]; CO_000DCC90_000D2760(s32 s); ~CO_000DCC90_000D2760(); };
struct Bs {
    Bs(void* s, s32 a) { func_00216FD0(this, s, a, 0); }
    Bs(void* s, s32 a, s32 b, s32 k) { func_002194A0(this, s, a, b, k); }
};
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs {
public:
    CSDLIB_RCPtr_CSDLIB_CScene(void* s, s32 a) : Bs(s, a) {}
    CSDLIB_RCPtr_CSDLIB_CScene(void* s, s32 a, s32 b, s32 k) : Bs(s, a, b, k) {}
    virtual void v0(); char pad[0x4];
};
extern "C" void CSDLIB_RCPtrAbs_Construct2(const CSDLIB_RCPtr_CSDLIB_CScene&, s32);
static inline s32 arg(void* v, s32 n, s32 i) { s32 r = 0; if (n >= i) sq_getstring(v, i, &r); return r; }
extern "C" s32 CAnim2dObject_SqPlay(void* self, void* v) {
    s32 n = func_00119AD0(v);
    if (n == 2) {
        CSDLIB_RCPtrAbs_Construct2(CSDLIB_RCPtr_CSDLIB_CScene(self, arg(v, n, 2)), 0);
        return 0;
    } else if (n == 3) {
        s32 a = arg(v, n, 2);
        CSDLIB_RCPtrAbs_Construct2(CSDLIB_RCPtr_CSDLIB_CScene(self, a, arg(v, n, 3), 1), 0);
        return 0;
    } else if (n == 4) {
        CO_000DCC90_000D2760 s(arg(v, n, 4));
        s32 k;
        if (!func_00100740(&s, D_007C54D8)) k = 1;
        else if (!func_00100740(&s, D_007C54E0)) k = 2;
        else if (!func_00100740(&s, D_007C54F0)) k = 3;
        else if (!func_00100740(&s, D_007C5500)) k = 5;
        else if (!func_00100740(&s, D_007C5510)) k = 7;
        else if (!func_00100740(&s, D_007C5528)) k = 6;
        else if (!func_00100740(&s, D_007C5538)) k = 4;
        else if (!func_00100740(&s, D_007C5540)) k = 0;
        else return sq_throwerror(v, D_007C5550);
        s32 a = arg(v, n, 2);
        CSDLIB_RCPtrAbs_Construct2(CSDLIB_RCPtr_CSDLIB_CScene(self, a, arg(v, n, 3), k), 0);
        return 0;
    }
    return sq_throwerror(v, D_007C5580);
}
/* CAnim2dObject_SqPlay was func_0021CDE0 (address 0x0021CDE0); evidence: analysis/naming/names.csv */
