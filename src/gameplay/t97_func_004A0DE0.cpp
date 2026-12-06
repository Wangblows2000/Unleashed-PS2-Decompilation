#include "common.h"
extern "C" {
void TMainTask_Construct(void* p);
void TMainTask_Destruct(void* p);
void func_00539F80(void* o, void* d, void* l);
void* func_000E5540(void* p, s32 n);
void TObject_Construct(void* p, void* x);
void func_000E2BC0(void* p);
void DisplayerBase_Construct2(void* p);
void func_000FD090(void* p);
void SquirrelObject_Construct(void* p);
void __construct_array(void* p, void* c, void* d, u32 sz, u32 n);
void func_004A0FC0(void* p);
void func_004A0F60(void* p);
void func_004A3CB0(void* p);
void func_004A0FF0(void* p);
extern void* D_00872CD8;
extern s8 D_00872C48;
extern char D_00877120[];
extern char D_008982A0[];
extern u8 D_0085B6E0[];
char* TCredit_Construct(char* self) {
    if (D_00872CD8 == 0) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_008982A0);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    TObject_Construct(self, func_000E5540(D_00872CD8, 0x11));
    *(void**)(self + 0x1C) = D_0085B6E0;
    func_000E2BC0(self + 0x20);
    DisplayerBase_Construct2(self + 0x144);
    func_000FD090(self + 0x17C);
    SquirrelObject_Construct(self + 0x1A8);
    {
        s32* a = (s32*)(self + 0x1BC);
        for (u32 i = 0; i < 3; i++) a[i] = 0;
    }
    SquirrelObject_Construct(self + 0x1C8);
    SquirrelObject_Construct(self + 0x1E4);
    {
        s32* a = (s32*)(self + 0x1FC);
        for (u32 i = 0; i < 3; i++) a[i] = 0;
    }
    SquirrelObject_Construct(self + 0x210);
    SquirrelObject_Construct(self + 0x224);
    SquirrelObject_Construct(self + 0x24C);
    __construct_array(self + 0x264, (void*)func_004A0FC0, (void*)func_004A0F60, 0x40, 6);
    {
        s32* a = (s32*)(self + 0x3E4);
        for (u32 i = 0; i < 3; i++) a[i] = 0;
    }
    func_004A3CB0(self + 0x3F0);
    func_004A0FF0(self);
    return self;
}
}
/* TCredit_Construct was func_004A0DE0 (address 0x004A0DE0); evidence: analysis/naming/names.csv */
