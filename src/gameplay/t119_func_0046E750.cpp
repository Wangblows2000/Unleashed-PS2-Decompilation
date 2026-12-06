#include "common.h"
struct MgrT { char p[0x28]; s32 m28; };
extern "C" {
extern MgrT* D_00872C08;
extern s8 D_00872C04;
extern u8 D_00874500[];
extern u8 D_00897EE8[];
extern u8 D_0087239C;
extern char D_007FCD50[], D_007FCD70[], D_007FCD88[];
extern char D_007FCBC0[], D_007FCD80[], D_007FCF40[], D_007FCE40[];
void func_000D0230(void* p);
void func_000D02D0(void* p, s32 f);
void func_00539F80(void* obj, void* dtor, void* chain);
void* func_00364F90();
s32 func_0036CE50(void* p);
void func_00681230(char* d, const char* s);
s32 func_00217A50(void* p, char* s);
void func_002178B0(void* p, char* s);
void func_00217920(void* p, char* s);
s32 func_00217440(void* p, char* s, char* n);
void func_002194A0(void* d, void* s, void* a, void* b, int n);
void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
}
static inline MgrT* Mgr() {
    if (!D_00872C08) {
        if (!D_00872C04) {
            func_000D0230(D_00874500);
            func_00539F80(D_00874500, (void*)func_000D02D0, D_00897EE8);
            D_00872C04 = 1;
        }
        D_00872C08 = (MgrT*)D_00874500;
    }
    return D_00872C08;
}
static inline bool IsX(char* self) {
    s32 c = Mgr()->m28 == 6;
    if (c) {
        if (!func_0036CE50(func_00364F90())) return false;
        return true;
    }
    if (*(u8*)(self + 0x70)) return true;
    return false;
}
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_0046E750(char* self) {
    char buf[0x28];
    u8 b = IsX(self);
    if (!b) func_00681230(buf, D_007FCD50);
    else func_00681230(buf, D_007FCD70);
    if (func_00217A50(self + 0x430, buf)) {
        if (!b) func_002178B0(self + 0x430, D_007FCD70);
        else func_002178B0(self + 0x430, D_007FCD50);
        { CSDLIB_RCPtr_CSDLIB_CScene o(self + 0x430, buf, D_007FCD88); CSDLIB_RCPtrAbs_Construct2(&o, 0); }
        func_00217920(self + 0x430, buf);
    }
    char* arr[5] = { D_007FCBC0, D_007FCD80, D_007FCF40, D_007FCE40, 0 };
    if (D_0087239C) {
        if (func_00217440(self + 0x430, buf, 0)) { CSDLIB_RCPtr_CSDLIB_CScene o(self + 0x430, buf, D_007FCD88); CSDLIB_RCPtrAbs_Construct2(&o, 0); }
    }
    for (int i = 0; arr[i] != 0; i++) {
        if (func_00217440(self + 0x430, buf, arr[i])) { CSDLIB_RCPtr_CSDLIB_CScene o(self + 0x430, buf, D_007FCD88); CSDLIB_RCPtrAbs_Construct2(&o, 0); }
    }
}
