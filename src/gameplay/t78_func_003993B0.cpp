#include "common.h"
extern "C" void TMainTask_Construct(void*);
extern "C" void func_000E4CE0(void*, s32);
extern "C" void func_00539F80(void* obj, void* dtor, void* node);
extern "C" int func_000E5540(void* p, int a);
extern "C" void func_00108940(void* self, void* src, int a);
extern "C" void func_003D7AB0(void* p);
extern "C" void func_000DA100(void* p);
extern void* D_00872CD8;
extern s8 D_00872C48;
extern u8 D_00877120[];
extern u8 D_00890EE0[];
extern "C" u8 D_008561B0[];
extern "C" u8 D_008561E0[];
struct B30_003993B0 { int w[12]; };
extern "C" char* func_003993B0(char* self, B30_003993B0* src) {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, (void*)func_000E4CE0, D_00890EE0);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    func_00108940(self, src, func_000E5540(D_00872CD8, 5));
    *(void**)(self + 0x1C) = D_008561B0;
    *(void**)(self + 0x48) = D_008561E0;
    *(u8*)(self + 0x170) = 0;
    *(B30_003993B0*)(self + 0x174) = *src;
    func_003D7AB0(self + 0x1A4);
    func_000DA100(self + 0x1C4);
    *(int*)(self + 0x1DC) = 0;
    return self;
}
