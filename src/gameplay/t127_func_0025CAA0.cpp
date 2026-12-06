#include "common.h"
extern "C" void* func_000D6BD0(unsigned int);
extern "C" void* __register_global_object(void* obj, void* dtor, void* node);
extern "C" {
void func_000E1670(void*);
void func_000E16E0(void*, s32);
void func_000E1750(void*);
void func_000E1BB0(void*, s32);
void func_000D2F60(void*);
void func_000D2F90(void*, s32);
void DisplayerListArray_Create(void*);
void TMainTask_Construct(void*);
void TMainTask_Destruct(void*, s32);
void func_000E5300(void*);
void func_000E52F0(void*, s32);
void func_000E52E0(void*);
void func_00680470(u32);
void func_000D8FB0(void*);
void func_0029DFE0(void*, void*);
extern void* D_00872CC0;
extern s8 D_00872C34;
extern u8 D_00874C40[];
extern u8 D_00881000[];
extern void* D_00872C64;
extern s8 D_00872C54;
extern u8 D_008771D0[];
extern u8 D_00881010[];
extern void* D_00872CD8;
extern s8 D_00872C48;
extern u8 D_00877120[];
extern u8 D_00881020[];
void MovieManager_Construct(void*);
void MovieManager_Destruct(void*, s32);
void func_0023BC40(void*);
void func_000E5460(void*);
void func_000E53B0(void*);
void func_000D3100(void*);
void func_000D9040(void*);
void func_000D23E0(void*, s32);
void CSDLIB_RCPtr_CSDLIB_CTexList_Destruct(void*, s32);
void func_000D6BF0(void*);
extern void* D_008730B0;
extern s8 D_008730B4;
extern u8 D_00880E70[];
extern u8 D_00881030[];
}
static inline void* Mgr4() {
    if (!D_008730B0) {
        if (!D_008730B4) {
            MovieManager_Construct(D_00880E70);
            __register_global_object(D_00880E70, (void*)MovieManager_Destruct, D_00881030);
            D_008730B4 = 1;
        }
        D_008730B0 = D_00880E70;
    }
    return D_008730B0;
}
static inline void* Mgr2() {
    if (!D_00872C64) {
        if (!D_00872C54) {
            func_000D2F60(D_008771D0);
            __register_global_object(D_008771D0, (void*)func_000D2F90, D_00881010);
            D_00872C54 = 1;
        }
        D_00872C64 = D_008771D0;
    }
    return D_00872C64;
}
static inline void* Mgr3() {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            __register_global_object(D_00877120, (void*)TMainTask_Destruct, D_00881020);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    return D_00872CD8;
}
class UnkVirt_0025CAA0 { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(f32); };
struct CD_000FD0C0 { char pad[0x2C]; ~CD_000FD0C0(); };
struct CD_FadeAdaptor { char pad[0x14]; ~CD_FadeAdaptor(); };
struct CD_00222E30 { char pad[0x14]; ~CD_00222E30(); };
struct M68;
static inline void h68b(M68* t) { if (t) func_000D23E0(t, 0); }
struct M68 { s32 w[5]; ~M68() { h68b(this); } };
struct P58;
struct P58 { void* p; ~P58() { CSDLIB_RCPtr_CSDLIB_CTexList_Destruct(p, 1); } };
struct In {
    void* owner; CD_000FD0C0 a; CD_FadeAdaptor b; CD_00222E30 c;
    P58 m58; char p5C[0xC]; M68 m68;
    static void operator delete(void* p) { func_000D6BF0(p); }
};
class CD_000D85F0 {
public:
    virtual ~CD_000D85F0();
};
class MTestMovie : public CD_000D85F0 {
public:
    In* m4;
    virtual ~MTestMovie();
    static void operator delete(void* p) { func_000D6BF0(p); }
};
MTestMovie::~MTestMovie() {
    func_0023BC40(Mgr4());
    ((UnkVirt_0025CAA0*)Mgr3())->v3(1.0f);
    func_000E5460(Mgr3());
    func_000E53B0(Mgr3());
    func_000D3100(Mgr2());
    func_000D9040(this);
    delete m4;
}
