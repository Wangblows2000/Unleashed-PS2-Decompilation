#include "common.h"
extern "C" s16 D_00802D20[];
extern "C" s16 D_00802D18[];
extern "C" char D_00802DA0[];
extern "C" char D_00802DC0[];
extern "C" char D_00802DC8[];
extern "C" char D_00803060[];
extern "C" char D_008030A8[];
extern "C" char D_00803100[];
extern "C" char D_00803110[];
extern "C" char D_00803120[];
extern "C" char D_00803130[];
extern "C" void func_004BD9A0(int);
extern "C" void func_004BDD30(int);
extern "C" int func_0040E580();
extern "C" void func_0040E5D0(int, int);
extern "C" void func_004BE290(int);
extern "C" int func_00420340();
extern "C" int func_00420540(int);
extern "C" int func_0041FE80(int, s16, u16);
extern "C" void func_00681230(char*, char*, int);
extern "C" int func_00217440(void*, void*, void*);
extern "C" void func_00218D20(void*, void*, void*, void*);
extern "C" void func_004B8030(void*, int);
extern "C" void func_002194A0(void* d, void* s, void* id, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, void* id, void* k, int n) { func_002194A0(this, s, id, k, n); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* id, void* k, int n) : Bs(s, id, k, n) {} virtual void v0(); char pad[0x4]; };
static inline void Mk(void* s, void* id, void* k, int n) { CSDLIB_RCPtr_CSDLIB_CScene a(s, id, k, n); CSDLIB_RCPtrAbs_Construct2(&a, 0); }
static inline s16 Abs(s16 v) { if (v < 0) v = -v; return v; }
static inline int Get(char* self, int i) {
    int r = func_00420540(func_00420340());
    s16 idx = *(s16*)(self + 0x678);
    s16 d = Abs((s16)(D_00802D20[idx] - *(s16*)(self + 0x664)));
    return func_0041FE80(r, idx, (u16)(i + d * 12));
}
extern "C" void MediaViewer_NextItemPage(char* self) {
    char nb[4];
    int t0[12];
    int t1[12];
    char s60[16];
    char s50[16];
    func_004BD9A0(0);
    func_004BDD30(0);
    func_0040E5D0(func_0040E580(), 0);
    func_004BE290(0);
    *(s16*)(self + 0x682) = 0;
    for (int i = 0; i < 12; i++) {
        t0[i] = Get(self, i);
    }
    (*(s16*)(self + 0x664))++;
    if (*(s16*)(self + 0x664) > D_00802D18[*(s16*)(self + 0x678)]) *(s16*)(self + 0x664) = D_00802D18[*(s16*)(self + 0x678)];
    for (int j = 0; j < 12; j++) {
        func_00681230(s60, D_00803060, j + 1);
        func_00681230(s50, D_008030A8, j + 1);
        if (!func_00217440(self + 0x1CC, s50, D_00802DA0)) Mk(self + 0x1CC, s50, D_00802DA0, 1);
        t1[j] = Get(self, j);
        int v = t1[j];
        if (v == 1 || v == 2) func_004B8030(self, j);
        bool b0 = t0[j] == 0 || t0[j] == 1;
        bool b1 = v == 0 || v == 1;
        bool b2 = t0[j] == 2 || t0[j] == 3;
        bool b3 = v == 2 || v == 3;
        if (b0 && b1) Mk(self + 0x1CC, s60, D_00803100, 1);
        else if (b0 && b3) Mk(self + 0x1CC, s60, D_00803110, 1);
        else if (b2 && b1) Mk(self + 0x1CC, s60, D_00803120, 1);
        else if (b2 && b3) Mk(self + 0x1CC, s60, D_00803130, 1);
        func_00681230(nb, D_00802DC0, j + 1 + *(s16*)(self + 0x664) * 12);
        func_00218D20(self + 0x1CC, s60, D_00802DC8, nb);
    }
    *(u8*)(self + 0x611) = 1;
}
/* MediaViewer_NextItemPage was func_004B6C70 (address 0x004B6C70); evidence: analysis/naming/names.csv */
