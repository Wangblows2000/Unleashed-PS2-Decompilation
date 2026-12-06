#include "common.h"
struct W19B { u32 d[4]; };
struct S509 { u32 d[8]; };
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" u8 D_00857580[];
extern "C" u8 D_008575B0[];
extern S509 D_00877120;
extern W19B D_00891500;
extern S509* D_00872CD8;
extern s8 D_00872C48;
extern "C" void TMainTask_Construct(S509*);
extern "C" void func_000E4CE0();
extern "C" void func_00539F80(S509* m, void (*d)(), W19B* b);
extern "C" int func_000E5540(S509*, int);
extern "C" void func_00108840(void*, int);
extern "C" void func_003D7AB0(void*);
extern "C" void func_000DA100(void*);
extern "C" void func_003D7E60(void*);
extern "C" void func_001F9D70(void*, void*);
extern "C" void func_003EE930(void*);
extern "C" C_0084A2C0 func_001F9D00(void*);
extern "C" void func_001F80F0(void*, C_0084A2C0*);
extern "C" void* func_003EE670(char* t, u8 a, void* b) {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(&D_00877120);
            func_00539F80(&D_00877120, func_000E4CE0, &D_00891500);
            D_00872C48 = 1;
        }
        D_00872CD8 = &D_00877120;
    }
    func_00108840(t, func_000E5540(D_00872CD8, 8));
    *(void**)(t + 0x1C) = D_00857580;
    *(void**)(t + 0x48) = D_008575B0;
    func_003D7AB0(t + 0x170);
    func_000DA100(t + 0x190);
    func_003D7E60(t + 0x1A8);
    *(u8*)(t + 0x1D0) = a;
    func_001F9D70(t + 0xC0, b);
    func_003EE930(t);
    C_0084A2C0 v = func_001F9D00(t + 0xC0);
    func_001F80F0(t, &v);
    return t;
}
