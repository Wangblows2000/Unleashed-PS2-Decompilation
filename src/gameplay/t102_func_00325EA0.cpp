#include "common.h"
// Constructor-style initialiser (TENTATIVE): base init via Gimmick_Construct2, two vtables, members and a 0x40-entry array.
struct W19B { u32 d[4]; };
struct S509 { u32 d[8]; };
struct T102Src { u32 d[18]; };
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
extern "C" u8 D_008542D0[];
extern "C" u8 D_00854300[];
extern "C" u8 D_0084A2C0[];
extern S509 D_00877120;
extern W19B D_008868A0;
extern S509* D_00872CD8;
extern s8 D_00872C48;
extern "C" void TMainTask_Construct(S509*);
extern "C" void TMainTask_Destruct();
extern "C" void func_00539F80(S509* m, void (*d)(), W19B* b);
extern "C" int func_000E5540(S509*, int);
extern "C" void Gimmick_Construct2(void*, void*, int);
extern "C" void NNModel_Construct(void*);
extern "C" void NNTexList_Construct(void*);
extern "C" void CVector_Construct54();
extern "C" void CVector_Destruct61();
extern "C" void __construct_array(void* p, void (*c)(), void (*d)(), int sz, int n);
extern "C" void func_001F94C0(void*);
extern "C" void func_00324EB0();
extern "C" void func_003262D0(void*);
extern "C" void func_003263A0(void*);
extern "C" void func_00326700(void*);
extern "C" C_0084A2C0 func_001F9D00(void* p);
extern "C" void func_001F80F0(void* p, const C_0084A2C0* v);
extern "C" char* GimEvilSpew_Construct(char* t, T102Src* src) {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(&D_00877120);
            func_00539F80(&D_00877120, TMainTask_Destruct, &D_008868A0);
            D_00872C48 = 1;
        }
        D_00872CD8 = &D_00877120;
    }
    Gimmick_Construct2(t, src, func_000E5540(D_00872CD8, 8));
    *(void**)(t + 0x1C) = D_008542D0;
    *(void**)(t + 0x48) = D_00854300;
    *(u8*)(t + 0x170) = 0;
    *(T102Src*)(t + 0x174) = *src;
    NNModel_Construct(t + 0x1BC);
    NNTexList_Construct(t + 0x1DC);
    *(int*)(t + 0x1F4) = 0;
    *(int*)(t + 0x1F8) = 0;
    *(int*)(t + 0x1FC) = 0;
    *(u8*)(t + 0x200) = 0;
    *(u8*)(t + 0x201) = 0;
    *(u8*)(t + 0x202) = 0;
    *(u8*)(t + 0x203) = 0;
    *(int*)(t + 0x204) = 0;
    *(int*)(t + 0x208) = 0;
    __construct_array(t + 0x210, CVector_Construct54, CVector_Destruct61, 0x50, 0x40);
    *(void**)(t + 0x161C) = D_0084A2C0;
    func_001F94C0(t + 0x1610);
    *(int*)(t + 0x1620) = -1;
    *(int*)(t + 0x1624) = -1;
    *(int*)(t + 0x1628) = 0;
    *(int*)(t + 0x162C) = 0;
    *(f32*)(t + 0x1A8) = 1.0f;
    func_00324EB0();
    func_003262D0(t);
    func_003263A0(t);
    func_00326700(t);
    func_001F80F0(t, &func_001F9D00(t + 0xC0));
    return t;
}
/* GimEvilSpew_Construct was func_00325EA0 (address 0x00325EA0); evidence: analysis/naming/names.csv */
