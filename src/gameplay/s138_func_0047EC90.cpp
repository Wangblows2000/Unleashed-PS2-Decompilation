#include "common.h"
struct W19B { u32 d[4]; };
struct S509 { u32 d[8]; };
struct Cp { u32 d[13]; };
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
class UnkVirt_0047EC90 { public: char pad[0x1C]; virtual void s0();
    virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5(); virtual void s6(); virtual void s7();
    virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11(); virtual void s12(); virtual void s13(); virtual void s14();
    virtual void s15(); virtual void s16(); virtual void s17(); virtual void s18(); virtual void s19(int a, int b); };
extern "C" u8 D_0085A590[];
extern "C" u8 D_0085A5C0[];
extern S509 D_00877120;
extern W19B D_00898050;
extern S509* D_00872CD8;
extern s8 D_00872C48;
extern "C" void TMainTask_Construct(S509*);
extern "C" void TMainTask_Destruct();
extern "C" void func_00539F80(S509* m, void (*d)(), W19B* b);
extern "C" int func_000E5540(S509*, int);
extern "C" void Gimmick_Construct2(void*, int, int);
extern "C" void NNModel_Construct(void*);
extern "C" void NNTexList_Construct(void*);
extern "C" void NNMotion_Construct(void*);
extern "C" void func_0047F140(void*);
extern "C" void func_0047F260(void*);
extern "C" void func_0047F340(void*);
extern "C" C_0084A2C0 func_001F9D00(void*);
extern "C" void func_001F80F0(void*, void*);
extern "C" void* GimEvilDrawbridge_Construct(char* t, char* s) {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(&D_00877120);
            func_00539F80(&D_00877120, TMainTask_Destruct, &D_00898050);
            D_00872C48 = 1;
        }
        D_00872CD8 = &D_00877120;
    }
    Gimmick_Construct2(t, (int)s, func_000E5540(D_00872CD8, 8));
    *(void**)(t + 0x1C) = D_0085A590;
    *(void**)(t + 0x48) = D_0085A5C0;
    *(Cp*)(t + 0x170) = *(Cp*)s;
    NNModel_Construct(t + 0x1A4);
    NNTexList_Construct(t + 0x1C4);
    NNMotion_Construct(t + 0x1DC);
    *(u8*)(t + 0x204) = 0;
    *(u8*)(t + 0x205) = 0;
    *(int*)(t + 0x20C) = 0;
    *(int*)(t + 0x210) = -1;
    *(int*)(t + 0x214) = -1;
    func_0047F140(t);
    func_0047F260(t);
    func_0047F340(t);
    { C_0084A2C0 v = func_001F9D00(t + 0xC0);
    func_001F80F0(t, &v); }
    ((UnkVirt_0047EC90*)t)->s19(2, 0x7D0);
    return t;
}
/* GimEvilDrawbridge_Construct was func_0047EC90 (address 0x0047EC90); evidence: analysis/naming/names.csv */
