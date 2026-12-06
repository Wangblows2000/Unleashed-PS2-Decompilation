#include "common.h"
extern "C" char D_007FA9B0[];
extern "C" char D_007FA9A0[];
extern "C" char D_007FA8C0[];
extern "C" char D_007FAA00[];
extern "C" char D_007FAA08[];
extern "C" char D_007FA890[];
extern "C" char D_007FAA18[];
extern "C" char D_007FAA28[];
extern "C" s32 D_0087F7BC[];
extern "C" s32 D_0087F7B4[];
struct Arr7 { int v[7]; };
extern "C" int D_007652B0[];
extern "C" int D_007652D0[];
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" void func_00218A70(void* a, void* b, void* c, int d);
extern "C" void func_00217920(void* a, void* b);
extern "C" void func_00445C60(void* a);
struct Bs { Bs(void* s, void* n) { func_002194A0(this, s, n, D_007FA8C0, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, void* n) : Bs(s, n) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_004432B0(char* self) {
    CSDLIB_RCPtr_CSDLIB_CScene a(self + 0x80C, D_007FA9B0);
    CSDLIB_RCPtrAbs_Construct2(&a, 0);
    CSDLIB_RCPtr_CSDLIB_CScene b(self + 0x80C, D_007FA9A0);
    CSDLIB_RCPtrAbs_Construct2(&b, 0);
    Arr7 t1;
    { int* q = D_007652B0; int* d = t1.v; int n = 7; do { *d++ = *q++; } while (--n > 0); }
    Arr7 t2;
    { int* q = D_007652D0; int* d = t2.v; int n = 7; do { *d++ = *q++; } while (--n > 0); }
    s32 s2 = D_0087F7B4[0];
    s32 s1 = D_0087F7BC[0];
    func_00218A70(self + 0x80C, D_007FA9A0, D_007FAA00, s1);
    unsigned i = 0;
    goto test;
body:
    if (s2 == t1.v[i]) {
        func_00218A70(self + 0x80C, D_007FA9A0, D_007FAA08, i);
        func_00218A70(self + 0x80C, D_007FA9A0, D_007FA890, i);
        func_00218A70(self + 0x80C, D_007FA9A0, D_007FAA18, i);
        func_00218A70(self + 0x80C, D_007FA9A0, D_007FAA28, s1 + t2.v[i]);
        goto done;
    }
    i++;
test:
    if (i < 7) goto body;
done:
    func_00217920(self + 0x80C, D_007FA9B0);
    func_00217920(self + 0x80C, D_007FA9A0);
    func_00445C60(self);
}
