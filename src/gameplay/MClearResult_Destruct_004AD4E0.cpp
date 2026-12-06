#include "common.h"
extern "C" void func_000D6BF0(void*);
extern "C" void TMainTask_Construct(void*);
extern "C" void TMainTask_Destruct();
extern "C" void func_000E5460(void*);
extern "C" void func_000E53B0(void*);
extern "C" void func_000D2F60(void*);
extern "C" void func_000D2F90();
extern "C" void func_000D3100(void*);
extern "C" void func_000D9040(void*);
extern "C" void func_000D91A0(void*, int);
extern "C" void func_004A9D90(void*, int);
extern "C" void func_00539F80(void*, void (*)(), void*);
class UnkS { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(f32); };
struct SA { char pad[0x20]; };
struct SB { char pad[0x20]; };
extern SA D_00877120;
extern SB D_008771D0;
extern UnkS* D_00872CD8;
extern s8 D_00872C48;
extern SB* D_00872C64;
extern s8 D_00872C54;
extern char D_008983C0[], D_008983F0[];
extern int D_0087C32C[4], D_0087C334[4];
class CD_000D85F0 { public: virtual ~CD_000D85F0(); int f4; };
class MClearResult : public CD_000D85F0 {
public:
    virtual ~MClearResult();
    void operator delete(void* p) { func_000D6BF0(p); }
};
#define INITA() if (!D_00872CD8) { if (!D_00872C48) { TMainTask_Construct(&D_00877120); func_00539F80(&D_00877120, TMainTask_Destruct, D_008983C0); D_00872C48 = 1; } D_00872CD8 = (UnkS*)&D_00877120; }
MClearResult::~MClearResult() {
    INITA()
    D_00872CD8->v3(1.0f);
    INITA()
    func_000E5460(D_00872CD8);
    INITA()
    func_000E53B0(D_00872CD8);
    if (!D_00872C64) {
        if (!D_00872C54) {
            func_000D2F60(&D_008771D0);
            func_00539F80(&D_008771D0, func_000D2F90, D_008983F0);
            D_00872C54 = 1;
        }
        D_00872C64 = &D_008771D0;
    }
    func_000D3100(D_00872C64);
    func_000D9040(this);
    func_000D91A0(this, 0x3C);
    D_0087C32C[0] = D_0087C334[0];
    func_004A9D90(*(void**)((char*)this + 4), 1);
}
