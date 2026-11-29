#include "common.h"
extern "C" void func_001F9760(void*, const void*);
class C_0084A2C0 { public: f32 x, y, z;
    C_0084A2C0(const void* p) { func_001F9760(this, p); }
    C_0084A2C0(const C_0084A2C0&);
    virtual ~C_0084A2C0() {} };
extern "C" void* func_000D6BD0(unsigned int);
extern "C" u8 D_00870C24;
class C_0084ACF0 { public: C_0084ACF0() {} virtual ~C_0084ACF0();
    static void* operator new(unsigned int n) { return func_000D6BD0(n); } };
class C_0084BCC0 : public C_0084ACF0 { public: u8 b; C_0084BCC0() : b(D_00870C24) {} virtual ~C_0084BCC0(); };
struct AP { C_0084ACF0* p; void reset(C_0084ACF0* q) { C_0084ACF0* o = p; p = q; delete o; } };
struct V12 { int a, b, c; };
extern "C" char D_007B18C0[];
extern "C" f32 D_00872E4C;
class UnkVirt_00183060 { public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(int);
};
extern "C" int func_00167510(void*, int*, f32*, int);
extern "C" f32 func_00167660(int);
extern "C" C_0084A2C0 func_0016F6D0(const void*, f32);
extern "C" int func_0018FD90(void*);
extern "C" void func_0018BAB0(void*, int);
extern "C" void func_001F94D0(void*, f32);
extern "C" void func_00183560(void*, C_0084A2C0*);
extern "C" void func_001856D0(void*, int);
extern "C" void func_00183660(void*);
extern "C" C_0084A2C0 func_000DB420(void*, const C_0084A2C0&);
extern "C" void func_000DCC90(V12*, void*);
extern "C" void func_000D2760(V12*, int);
extern "C" char* func_0016B8F0(void*);
extern "C" char* func_001761D0(void*, V12*);
extern "C" void func_0016E760(void*, void*);
extern "C" int func_00184920(void*);
extern "C" void func_00183060(UnkVirt_00183060* sv, void* a) {
    char* self = (char*)sv;
    int i;
    f32 f;
    f32 k;
    if (func_00167510(*(void**)(self + 0x114), &i, &f, 8) != 0) {
        k = f * func_00167660(i);
    } else {
        k = D_00872E4C;
    }
    C_0084A2C0 v = func_0016F6D0(self + 0x290, k);
    if (func_0018FD90(self)) func_0018BAB0(self, 1);
    func_001F94D0(self + 0x130, 1.0f);
    func_00183560(self, &v);
    func_001856D0(self, 0x1A);
    C_0084A2C0 o(self + 0x290);
    func_00183660(self);
    func_000DB420(self + 0x290, o);
    func_000DB420(self + 0x350, v);
    {
        V12 t;
        func_000DCC90(&t, D_007B18C0);
        AP* ap = (AP*)(func_001761D0(func_0016B8F0(*(void**)(self + 0xD0)) + 0x28, &t) + 0xC);
        ap->reset(new C_0084BCC0);
        func_000D2760(&t, -1);
    }
    func_0016E760(self, a);
    if (func_00184920(self)) {
        *(int*)(self + 0x290) = 0;
        *(f32*)(self + 0x294) = 1.0f;
        *(int*)(self + 0x298) = 0;
    }
    sv->v36(0);
    func_001856D0(self, 0x25);
}
