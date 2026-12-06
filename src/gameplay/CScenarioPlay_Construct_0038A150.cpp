#include "common.h"
extern "C" u8 D_00877120[];
extern "C" u8 D_00890D80[];
extern "C" u8 D_0087C7C0[];
extern "C" u8 D_00890D90[];
extern "C" u8 D_00855A10[];
extern "C" u8 D_00855A40[];
extern "C" s32 D_00890D60[];
extern "C" void* D_00872CD8;
extern "C" s8 D_00872C48;
extern "C" void* D_00872D88;
extern "C" s8 D_00872D50;
extern "C" s32 D_00871B88;
extern "C" void* D_008733FC;
extern "C" s32 D_008733F8;
extern "C" s32 D_0087201C;
extern "C" s32 D_00873404;
extern "C" void* D_00872CE8;
extern "C" s32 D_008713BC;
extern "C" void TMainTask_Construct(void* p);
extern "C" void TMainTask_Destruct(void* p);
extern "C" void CMessageManager_Construct(void* p);
extern "C" void CMessageManager_Destruct(void* p);
extern "C" void func_00539F80(void* p, void (*d)(void*), void* c);
extern "C" s32 func_000E5540(void* p, s32 n);
extern "C" void TObject_Construct(char* self, s32 a);
extern "C" void CMessageActor_Construct(char* p);
extern "C" void CNutsScenario_Construct(char* p, char* s);
extern "C" void func_000FD090(char* p);
extern "C" void func_0038D7C0(char* p);
extern "C" void func_00109F00(void* p, s32 a, char* b);
extern "C" s32 func_0010BB70(char* p);
extern "C" void func_000FE160(char* p, char* q);
extern "C" char* func_000FDA10(char* p, s32 a);
extern "C" void func_0038E000(char* p, s32 a);
extern "C" void func_002A3540(char* p, s32 a);
extern "C" void func_001FA0A0(char* p);
extern "C" void func_000EFA30(void* p, s32 a);
extern "C" char* CScenarioPlay_Construct(char* self, s32 a1, char* a2, s32 a3, s32 a4) {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, TMainTask_Destruct, D_00890D80);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    TObject_Construct(self, func_000E5540(D_00872CD8, 3));
    CMessageActor_Construct(self + 0x20);
    *(void**)(self + 0x1C) = D_00855A10;
    *(void**)(self + 0x48) = D_00855A40;
    CNutsScenario_Construct(self + 0x50, self);
    func_000FD090(self + 0xCC);
    func_000FD090(self + 0xF8);
    func_000FD090(self + 0x124);
    func_0038D7C0(self + 0x1F0);
    *(u8*)(self + 0x234) = 0;
    *(s32*)(self + 0x0) = D_00871B88;
    D_008733FC = self;
    char* b = self;
    if (self) {
        b = self + 0x20;
    }
    if (!D_00872D88) {
        if (!D_00872D50) {
            CMessageManager_Construct(D_0087C7C0);
            func_00539F80(D_0087C7C0, CMessageManager_Destruct, D_00890D90);
            D_00872D50 = 1;
        }
        D_00872D88 = D_0087C7C0;
    }
    func_00109F00(D_00872D88, 1, b);
    D_008733F8 = func_0010BB70(self + 0x20);
    *(s32*)(self + 0x4C) = a1;
    *(s32*)(self + 0x6C) = 0;
    *(s32*)(self + 0x70) = 0;
    *(s32*)(self + 0x1D8) = 0;
    *(s32*)(self + 0x74) = 0;
    *(u8*)(self + 0x1D4) = 0;
    *(u8*)(self + 0x1D5) = 0;
    *(s32*)(self + 0xC4) = 0;
    *(s32*)(self + 0xC8) = 0;
    *(u8*)(self + 0x1D7) = 2;
    *(s32*)(self + 0x1DC) = D_0087201C;
    *(s32*)(self + 0x1E4) = 0;
    *(s32*)(self + 0x1E0) = 0;
    D_00873404 = 0;
    *(s32*)(self + 0x1E8) = 0;
    *(s32*)(self + 0x1EC) = 0;
    *(u8*)(self + 0x1D6) = 0;
    *(s32*)(self + 0x78) = 0;
    *(s32*)(self + 0x7C) = a3;
    *(s32*)(self + 0x80) = a4;
    for (int i = 0; i < 8; i++) *(s32*)(self + (i << 2) + 0x84) = -1;
    for (int i = 0; i < 8; i++) *(s32*)(self + (i << 2) + 0xA4) = 0;
    for (int i = 0; i < 4; i++) D_00890D60[i] = 0;
    func_000FE160(self + 0x124, a2);
    func_000FE160(self + 0xCC, func_000FDA10(a2, 0));
    func_000FE160(self + 0xF8, func_000FDA10(a2, 1));
    func_0038E000(self + 0x50, a4);
    func_002A3540(self + 0x50, *(s32*)(func_000FDA10(self + 0xCC, *(s32*)(self + 0x7C)) + 0x14));
    func_001FA0A0(self + 0x150);
    *(s32*)(self + 0x74) = *(s32*)(self + 0x5C);
    *(s32*)(self + 0x1D0) = -1;
    if (*(s32*)(self + 0x4C) == 0) {
        if (D_00872CE8) func_000EFA30(D_00872CE8, 1);
        D_008713BC = 0;
    }
    return self;
}
/* CScenarioPlay_Construct was func_0038A150 (address 0x0038A150); evidence: analysis/naming/names.csv */
