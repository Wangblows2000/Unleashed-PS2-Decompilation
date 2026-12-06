#include "common.h"
extern "C" void func_00539F80(void*, void (*)(), void*);
extern "C" void MovieManager_Construct(void*);
extern "C" void MovieManager_Destruct();
extern "C" void TMainTask_Construct(void*);
extern "C" void TMainTask_Destruct();
extern "C" void func_000D2F60(void*);
extern "C" void func_000D2F90();
extern "C" void func_0023BC40(void*);
extern "C" void func_000E53B0(void*);
extern "C" void func_000D3100(void*);
extern "C" void func_000D9040(int);
extern "C" void func_0030A500(void*, int);
extern "C" void func_000D6BF0(void*);
extern "C" s8 D_008730B4;
extern "C" char* D_008730B0;
extern "C" char D_00880E70[];
extern "C" char D_00891150[];
extern "C" s8 D_00872C48;
extern "C" char* D_00872CD8;
extern "C" char D_00877120[];
extern "C" char D_00891120[];
extern "C" s8 D_00872C54;
extern "C" char* D_00872C64;
extern "C" char D_008771D0[];
extern "C" char D_00891140[];
static inline char* instA() {
    if (D_008730B0 == 0) {
        if (!D_008730B4) {
            MovieManager_Construct(D_00880E70);
            func_00539F80(D_00880E70, MovieManager_Destruct, D_00891150);
            D_008730B4 = 1;
        }
        D_008730B0 = D_00880E70;
    }
    return D_008730B0;
}
class UnkVirt_003C6D50 { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(f32); };
static inline UnkVirt_003C6D50* instB() {
    if (D_00872CD8 == 0) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, TMainTask_Destruct, D_00891120);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    return (UnkVirt_003C6D50*)D_00872CD8;
}
static inline char* instC() {
    if (D_00872C64 == 0) {
        if (!D_00872C54) {
            func_000D2F60(D_008771D0);
            func_00539F80(D_008771D0, func_000D2F90, D_00891140);
            D_00872C54 = 1;
        }
        D_00872C64 = D_008771D0;
    }
    return D_00872C64;
}
struct CD_002E4B50 { ~CD_002E4B50(); int a; };
struct CD_00305810 { ~CD_00305810(); int a; int b; };
struct CD_0031B510 { ~CD_0031B510(); int a; };
struct M1C { void* p; ~M1C() { func_0030A500(p, 1); } M1C(void* q) : p(q) {} M1C() {} void swap(M1C& o) { void* t = p; p = o.p; o.p = t; } void reset() { M1C(0).swap(*this); } };
struct CD_003C6D50 {
    int x0; char pad4[8];
    CD_0031B510 xC; CD_00305810 x10; CD_002E4B50 x18; M1C x1C;
    ~CD_003C6D50();
    void operator delete(void* p) { func_000D6BF0(p); }
};
CD_003C6D50::~CD_003C6D50() {
    x1C.reset();
    func_0023BC40(instA());
    instB()->v3(1.0f);
    func_000E53B0(instB());
    func_000D3100(instC());
    func_000D9040(x0);
}
