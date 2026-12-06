#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
struct V19 { char pad[0x1C]; virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3(); virtual void a4(); virtual void a5(); virtual void a6(); virtual void a7(); virtual void a8(); virtual void a9(); virtual void a10(); virtual void a11(); virtual void a12(); virtual void a13(); virtual void a14(); virtual void a15(); virtual void a16(); virtual void a17(); virtual void a18(); virtual void a19(int, int); };
struct W19B { u32 d[4]; };
struct S509 { u32 d[8]; };
struct W17 { u32 d[17]; };
extern "C" u8 D_00857F50[];
extern "C" u8 D_00857F80[];
extern S509 D_00877120;
extern W19B D_008920D0;
extern S509* D_00872CD8;
extern s8 D_00872C48;
extern "C" void TMainTask_Construct(S509*);
extern "C" void TMainTask_Destruct();
extern "C" void func_00539F80(S509* m, void (*d)(), W19B* b);
extern "C" int func_000E5540(S509*, int);
extern "C" void Gimmick_Construct2(void*, void*, int);
extern "C" void NNModel_Construct(void*);
extern "C" void NNTexList_Construct(void*);
extern "C" void NNMotion_Construct(void*);
extern "C" void __construct_array(void*, void*, void*, int, int);
extern "C" void CVector_Construct2();
extern "C" void CVector_Destruct();
extern "C" void func_00411350(void*);
extern "C" void func_00411450(void*);
extern "C" void func_004115D0(void*);
extern "C" C_0084A2C0 func_001F9D00(void*);
extern "C" void func_001F80F0(void*, C_0084A2C0&);
extern "C" void* GimEvilCrank_Construct(char* t, char* s) {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(&D_00877120);
            func_00539F80(&D_00877120, TMainTask_Destruct, &D_008920D0);
            D_00872C48 = 1;
        }
        D_00872CD8 = &D_00877120;
    }
    Gimmick_Construct2(t, s, func_000E5540(D_00872CD8, 5));
    *(void**)(t + 0x1C) = D_00857F50;
    *(void**)(t + 0x48) = D_00857F80;
    *(char*)(t + 0x170) = 0;
    *(W17*)(t + 0x174) = *(W17*)s;
    NNModel_Construct(t + 0x1B8);
    NNTexList_Construct(t + 0x1D8);
    NNMotion_Construct(t + 0x1F0);
    *(char*)(t + 0x219) = 0;
    *(char*)(t + 0x21A) = 0;
    *(int*)(t + 0x21C) = 0;
    __construct_array(t + 0x250, (void*)CVector_Construct2, (void*)CVector_Destruct, 0x10, 2);
    *(int*)(t + 0x290) = -1;
    *(int*)(t + 0x294) = -1;
    func_00411350(t);
    func_00411450(t);
    func_004115D0(t);
    {
        C_0084A2C0 tmp = func_001F9D00(t + 0xC0);
        func_001F80F0(t, tmp);
    }
    ((V19*)t)->a19(2, 0x7D0);
    *(float*)(t + 0x228) = *(float*)(t + 0x224);
    return t;
}
/* GimEvilCrank_Construct was func_00410E40 (address 0x00410E40); evidence: analysis/naming/names.csv */
