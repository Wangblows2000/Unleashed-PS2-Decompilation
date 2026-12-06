#include "common.h"
extern "C" char D_007D4FB0[];
extern "C" char D_007D4FB8[];
extern "C" int D_0087F7B0[6];
struct CD_000D2760 {
    u32 w0;
    s32 n;
    char* p;
    CD_000D2760(const CD_000D2760&);
    ~CD_000D2760();
    const char* c_str() { return (w0 & 1) ? p : (char*)this + 1; }
};
struct Cnt003378E0 {
    s32 n;
    void inc() {
        if (n >= 0) n++;
    }
};
struct O_003378E0 {
    char p0[0x5C];
    u32 n5C;
    char p60[0x70 - 0x60];
    s32 f70;
    char p74[0x80 - 0x74];
    Cnt003378E0 m80;
    char p84[0x1BC - 0x84];
    char m1BC[4];
};
extern "C" s32 func_0010D300(int* p);
extern "C" void func_00335D80(O_003378E0* s);
extern "C" CD_000D2760 func_00332790(O_003378E0* self, u32 i);
extern "C" s32 func_00217440(void* a, const char* s, const char* t);
extern "C" void func_00217920(void* a, const char* s);
extern "C" void func_002194A0(void* d, void* s, const char* a, const char* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct Bs { Bs(void* s, const char* t, const char* u) { func_002194A0(this, s, t, u, 1); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s, const char* t, const char* u) : Bs(s, t, u) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_003378E0(O_003378E0* s) {
    if (func_0010D300(D_0087F7B0)) {
        if (s->n5C) {
            for (u32 i = 0; i < 3; i++) {
                CD_000D2760 name(func_00332790(s, i));
                if (!func_00217440(s->m1BC, name.c_str(), D_007D4FB8)) {
                    CSDLIB_RCPtr_CSDLIB_CScene l(s->m1BC, name.c_str(), D_007D4FB0);
                    CSDLIB_RCPtrAbs_Construct2(&l, 0);
                }
                if (i == 1) {
                    func_00217920(s->m1BC, name.c_str());
                }
            }
        }
    } else {
        func_00335D80(s);
    }
    s->f70 = -1;
    s32* c = &s->m80.n;
    if (s->m80.n >= 0) {
        *c = s->m80.n + 1;
    }
}
