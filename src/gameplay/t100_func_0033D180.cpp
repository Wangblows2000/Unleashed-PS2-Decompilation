#include "common.h"
extern "C" void func_0030A500(void* p, s32 n);
extern "C" void func_000FC870();
extern "C" void func_0033D320(void* p);
extern "C" void func_000D9040(void* p);
extern "C" void func_00539F80(void* p, void (*d)(void*, s32), void* r);
extern "C" char D_00880E70[];
extern "C" char D_00886A10[];
extern "C" char* D_008730B0;
extern "C" s8 D_008730B4;
extern "C" void MovieManager_Construct(void* p);
extern "C" void MovieManager_Destruct(void* p, s32 n);
extern "C" void func_0023BC40(void* p);
extern "C" char D_008771D0[];
extern "C" char D_00886A00[];
extern "C" char* D_00872C64;
extern "C" s8 D_00872C54;
extern "C" void func_000D2F60(void* p);
extern "C" void func_000D2F90(void* p, s32 n);
extern "C" void func_000D3100(void* p);
static inline char* GetA() {
    if (D_008730B0 == 0) {
        if (D_008730B4 == 0) {
            MovieManager_Construct(D_00880E70);
            func_00539F80(D_00880E70, MovieManager_Destruct, D_00886A10);
            D_008730B4 = 1;
        }
        D_008730B0 = D_00880E70;
    }
    return D_008730B0;
}
static inline char* GetB() {
    if (D_00872C64 == 0) {
        if (D_00872C54 == 0) {
            func_000D2F60(D_008771D0);
            func_00539F80(D_008771D0, func_000D2F90, D_00886A00);
            D_00872C54 = 1;
        }
        D_00872C64 = D_008771D0;
    }
    return D_00872C64;
}
class CD_0031B510 { public: char pad[8]; ~CD_0031B510(); };
class CD_00305810 { public: char pad[0x10]; ~CD_00305810(); };
class CD_CNutsWorld { public: char pad[0x370]; ~CD_CNutsWorld(); };
class CD_000FD0C0 { public: char pad[0x2C]; ~CD_000FD0C0(); };
class CD_002E4B50 { public: char pad[4]; ~CD_002E4B50(); };
struct H {
    void* p;
    H() : p(0) {}
    ~H() { func_0030A500(p, 1); }
    void swap(H& o) { void* t = p; p = o.p; o.p = t; }
    void reset() { H().swap(*this); }
};
class T_0033D180 {
public:
    void* f0;
    char pad4[8];
    CD_0031B510 mC;
    CD_00305810 m14;
    CD_CNutsWorld m24;
    CD_000FD0C0 m394;
    CD_002E4B50 m3C0;
    H h3C4;
    char pad3C8[4];
    CD_000FD0C0 m3CC;
    ~T_0033D180();
};
T_0033D180::~T_0033D180() {
    h3C4.reset();
    func_000FC870();
    func_0023BC40(GetA());
    func_0033D320(this);
    func_000D3100(GetB());
    func_000D9040(f0);
}
