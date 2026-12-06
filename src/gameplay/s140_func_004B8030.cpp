#include "common.h"
extern "C" char D_008030A8[], D_008030B8[];
extern "C" s16 D_00802D20[];
extern "C" void func_00681230(void*, void*, int);
extern "C" void* func_00420340();
extern "C" void* func_00420540(void*);
extern "C" int func_0041FE80(void*, int, u16);
extern "C" void func_00217920(void*, void*);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
struct Str { char b[8]; };
static inline int chk(char* s, int n) {
    void* o = func_00420540(func_00420340());
    s16 d = D_00802D20[*(s16*)(s + 0x678)] - *(s16*)(s + 0x664);
    if (d < 0) d = (s16)-d;
    return func_0041FE80(o, *(s16*)(s + 0x678), n + d * 12);
}
extern "C" void func_004B8030(char* s, int n) {
    Str str;
    func_00681230(&str, D_008030A8, n + 1);
    if (chk(s, n) == 1 || chk(s, n) == 2) {
        func_00217920(s + 0x1CC, &str);
        CSDLIB_RCPtr_CSDLIB_CScene a(s + 0x1CC, &str, D_008030B8);
        CSDLIB_RCPtrAbs_Construct2(&a, 0);
    }
}
