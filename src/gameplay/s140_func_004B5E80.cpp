#include "common.h"
extern "C" char D_00803060[], D_00803070[], D_00802DC0[], D_00802DC8[];
extern "C" s16 D_00802D20[];
extern "C" void func_00681230(void*, void*, int);
extern "C" void* func_00420340();
extern "C" void* func_00420540(void*);
extern "C" int func_0041FE80(void*, int, u16);
extern "C" void func_00217920(void*, void*);
extern "C" void func_00218A70(void*, void*, void*, int);
extern "C" void func_00218D20(void*, void*, void*, void*);
extern "C" void* MediaViewer_GetOpenMotionName(void*, int);
extern "C" void func_004B8030(void*, int);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* a, void* b) { func_002194A0(this, s, a, b, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* a, void* b) : Bs(s, a, b) {} virtual void v0(); char pad[0x4]; };
struct Str { char b[16]; };
struct Str4 { char b[4]; };
extern "C" void func_004B5E80(char* s) {
    int i;
    for (i = 0; i < 12; i++) {
        Str a;
        Str4 b;
        int n = i + 1 + *(s16*)(s + 0x664) * 12;
        func_00681230(&a, D_00803060, i + 1);
        func_00218A70(s + 0x1CC, &a, D_00803070, *(s16*)(s + 0x664));
        func_00681230(&b, D_00802DC0, n);
        func_00218D20(s + 0x1CC, &a, D_00802DC8, &b);
        func_00217920(s + 0x1CC, &a);
        void* o = func_00420540(func_00420340());
        s16 d = D_00802D20[*(s16*)(s + 0x678)] - *(s16*)(s + 0x664);
        if (d < 0) d = (s16)-d;
        int r = func_0041FE80(o, *(s16*)(s + 0x678), i + d * 12);
        CSDLIB_RCPtr_CSDLIB_CScene c(s + 0x1CC, &a, MediaViewer_GetOpenMotionName(s, r));
        CSDLIB_RCPtrAbs_Construct2(&c, 0);
        func_004B8030(s, i);
    }
}
