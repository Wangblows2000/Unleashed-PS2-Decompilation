#include "common.h"
extern "C" void* D_00872CD8;
extern "C" s8 D_00872C48;
extern "C" u8 D_00877120[];
extern "C" u8 D_008B4030[];
extern "C" u8 D_00861CB0[];
extern "C" void TMainTask_Construct(void* p);
extern "C" void TMainTask_Destruct(void* p, s32 f);
extern "C" void func_00539F80(void* obj, void* dtor, void* chain);
extern "C" int func_000E5540(void* p, int n);
extern "C" void TObject_Construct(void* t, int a);
extern "C" void func_000FD090(void* p);
extern "C" void* func_000D6BD0(int n);
extern "C" void* func_0068E220(void* p);
extern "C" void* IChangeScreen_Construct(char* t) {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_008B4030);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    TObject_Construct(t, func_000E5540(D_00872CD8, 0xC));
    *(void**)(t + 0x1C) = D_00861CB0;
    *(int*)(t + 0x24) = 0;
    *(int*)(t + 0x28) = 3;
    *(int*)(t + 0x2C) = 3;
    func_000FD090(t + 0x30);
    *(int*)(t + 0x5C) = 0;
    *(int*)(t + 0x60) = 0;
    func_000FD090(t + 0x64);
    *(u8*)(t + 0x90) = 0;
    for (int i = 0; i < 4; i++) *(u8*)(t + 0x20 + i) = 0;
    void* o = func_000D6BD0(0x7C);
    if (o) o = func_0068E220(o);
    *(void**)(t + 0x60) = o;
    return t;
}
/* IChangeScreen_Construct was func_0068EEF0 (address 0x0068EEF0); evidence: analysis/naming/names.csv */
