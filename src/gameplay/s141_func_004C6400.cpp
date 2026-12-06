#include "common.h"
struct W19B { u32 d[4]; };
struct S509 { u32 d[8]; };
struct B48 { u32 d[12]; };
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" u8 D_0085C050[];
extern "C" u8 D_0085C080[];
extern S509 D_00877120;
extern W19B D_008985C0;
extern S509* D_00872CD8;
extern s8 D_00872C48;
extern "C" void TMainTask_Construct(S509*);
extern "C" void TMainTask_Destruct();
extern "C" void func_00539F80(S509* m, void (*d)(), W19B* b);
extern "C" int func_000E5540(S509*, int);
extern "C" void Gimmick_Construct2(void*, int, int);
extern "C" C_0084A2C0 func_001F9D00(void*);
extern "C" void func_001F80F0(void*, const C_0084A2C0&);
extern "C" void* GimEntrWarpGate_Construct(char* t, B48* src) {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(&D_00877120);
            func_00539F80(&D_00877120, TMainTask_Destruct, &D_008985C0);
            D_00872C48 = 1;
        }
        D_00872CD8 = &D_00877120;
    }
    Gimmick_Construct2(t, (int)src, func_000E5540(D_00872CD8, 8));
    *(void**)(t + 0x1C) = D_0085C050;
    *(void**)(t + 0x48) = D_0085C080;
    *(B48*)(t + 0x170) = *src;
    *(int*)(t + 0x1A0) = -1;
    *(int*)(t + 0x1A4) = -1;
    *(int*)(t + 0x1A8) = 0;
    C_0084A2C0 v = func_001F9D00(t + 0xC0);
    func_001F80F0(t, v);
    return t;
}
/* GimEntrWarpGate_Construct was func_004C6400 (address 0x004C6400); evidence: analysis/naming/names.csv */
