#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
struct V19 { char pad[0x1C]; virtual void a0(); virtual void a1(); virtual void a2(); virtual void a3(); virtual void a4(); virtual void a5(); virtual void a6(); virtual void a7(); virtual void a8(); virtual void a9(); virtual void a10(); virtual void a11(); virtual void a12(); virtual void a13(); virtual void a14(); virtual void a15(); virtual void a16(); virtual void a17(); virtual void a18(); virtual void a19(int, int); };
struct W19B { u32 d[4]; };
struct S509 { u32 d[8]; };
struct W15 { u32 d[15]; };
extern "C" u8 D_00857D40[];
extern "C" u8 D_00857D70[];
extern S509 D_00877120;
extern W19B D_00891FF0;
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
extern "C" void func_00409B10(void*);
extern "C" void func_00409C30(void*);
extern "C" void func_00409ED0(void*);
extern "C" C_0084A2C0 func_001F9D00(void*);
extern "C" void func_001F80F0(void*, C_0084A2C0&);
extern "C" void* GimCommonDoor_Construct(char* t, char* s) {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(&D_00877120);
            func_00539F80(&D_00877120, TMainTask_Destruct, &D_00891FF0);
            D_00872C48 = 1;
        }
        D_00872CD8 = &D_00877120;
    }
    Gimmick_Construct2(t, s, func_000E5540(D_00872CD8, 8));
    *(void**)(t + 0x1C) = D_00857D40;
    *(void**)(t + 0x48) = D_00857D70;
    *(W15*)(t + 0x170) = *(W15*)s;
    NNModel_Construct(t + 0x1AC);
    NNTexList_Construct(t + 0x1CC);
    NNMotion_Construct(t + 0x1E4);
    *(int*)(t + 0x20C) = 0;
    *(char*)(t + 0x210) = 0;
    *(char*)(t + 0x211) = 0;
    *(char*)(t + 0x212) = 0;
    *(int*)(t + 0x214) = 0;
    *(int*)(t + 0x218) = -1;
    *(int*)(t + 0x21C) = -1;
    func_00409B10(t);
    func_00409C30(t);
    func_00409ED0(t);
    {
        C_0084A2C0 tmp = func_001F9D00(t + 0xC0);
        func_001F80F0(t, tmp);
    }
    ((V19*)t)->a19(2, 0x7D0);
    return t;
}
/* GimCommonDoor_Construct was func_00409760 (address 0x00409760); evidence: analysis/naming/names.csv */
