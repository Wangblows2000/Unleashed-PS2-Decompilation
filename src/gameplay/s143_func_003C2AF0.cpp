#include "common.h"
struct W19B { u32 d[4]; };
struct S509 { u32 d[8]; };
struct B88 { u32 d[22]; };
extern "C" void func_00517E30(void*, void*);
class C_0084A2C0 { public: char pad[0xC]; C_0084A2C0(void* s) { func_00517E30(this, s); } virtual ~C_0084A2C0() {} };
extern "C" u8 D_00856860[];
extern "C" u8 D_00856890[];
extern S509 D_00877120;
extern S509 D_0087C7C0;
extern W19B D_008910A0;
extern W19B D_008910B0;
extern S509* D_00872CD8;
extern s8 D_00872C48;
extern S509* D_00872D88;
extern s8 D_00872D50;
extern void* D_00871D4C;
extern void* D_00872CF0;
extern "C" void TMainTask_Construct(S509*);
extern "C" void TMainTask_Destruct();
extern "C" void CMessageManager_Construct(S509*);
extern "C" void CMessageManager_Destruct();
extern "C" void func_00539F80(S509* m, void (*d)(), W19B* b);
extern "C" int func_000E5540(S509*, int);
extern "C" void Gimmick_Construct(void*, int);
extern "C" void func_00109F00(S509*, int, void*);
extern "C" void func_003C2E40(void*);
extern "C" void func_003C3040(void*);
extern "C" void func_001F80F0(void*, void*);
extern "C" void* GimEvilGroundBox_Construct(char* t, B88* src) {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(&D_00877120);
            func_00539F80(&D_00877120, TMainTask_Destruct, &D_008910A0);
            D_00872C48 = 1;
        }
        D_00872CD8 = &D_00877120;
    }
    Gimmick_Construct(t, func_000E5540(D_00872CD8, 8));
    *(void**)(t + 0x1C) = D_00856860;
    *(void**)(t + 0x48) = D_00856890;
    *(B88*)(t + 0x170) = *src;
    *(void**)t = D_00871D4C;
    *(int*)(t + 0x1CC) = 0;
    *(int*)(t + 0x1D0) = 0;
    *(int*)(t + 0x1D4) = 0;
    *(void**)(t + 0x1C8) = D_00872CF0;
    char* m = t;
    if (t) m = t + 0x20;
    if (!D_00872D88) {
        if (!D_00872D50) {
            CMessageManager_Construct(&D_0087C7C0);
            func_00539F80(&D_0087C7C0, CMessageManager_Destruct, &D_008910B0);
            D_00872D50 = 1;
        }
        D_00872D88 = &D_0087C7C0;
    }
    func_00109F00(D_00872D88, 1, m);
    func_003C2E40(t);
    func_003C3040(t);
    for (int i = 0; i < 4; i++) *(int*)(t + 0x1D8 + i * 4) = 0;
    C_0084A2C0 v(t + 0x178);
    func_001F80F0(t, &v);
    return t;
}
/* GimEvilGroundBox_Construct was func_003C2AF0 (address 0x003C2AF0); evidence: analysis/naming/names.csv */
