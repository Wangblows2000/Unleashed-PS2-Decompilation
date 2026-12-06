#include "common.h"
struct B80 { int w[20]; };
extern "C" void* D_00872CD8;
extern "C" s8 D_00872C48;
extern "C" char D_00877120[];
extern "C" char D_00858BE0[];
extern "C" char D_00858C10[];
extern "C" char D_00897800[];
extern "C" void TMainTask_Construct(void*);
extern "C" void func_00539F80(void*, void (*)(), void*);
extern "C" void func_000E4CE0();
extern "C" int func_000E5540(void*, int);
extern "C" void func_00108940(void*, void*, int);
extern "C" void func_003D7AB0(void*);
extern "C" void func_000DA100(void*);
extern "C" void func_00424D00();
extern "C" char* func_00425360(char* self, B80* src) {
    if (D_00872CD8 == 0) {
        if (D_00872C48 == 0) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, func_000E4CE0, D_00897800);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    func_00108940(self, src, func_000E5540(D_00872CD8, 5));
    *(void**)(self + 0x1C) = D_00858BE0;
    *(void**)(self + 0x48) = D_00858C10;
    *(B80*)(self + 0x170) = *src;
    func_003D7AB0(self + 0x1C0);
    func_000DA100(self + 0x1E0);
    for (int i = 0; i < 2; i++) { *(int*)(self + 0x1F8 + i * 8) = -1; *(int*)(self + 0x1FC + i * 8) = -1; }
    func_00424D00();
    return self;
}
