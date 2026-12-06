#include "common.h"
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void TMainTask_Construct(void*);
extern "C" void func_000E4CE0();
extern "C" int func_000E5540(void*, int);
extern "C" void func_0010BA30(void*);
extern "C" void func_004045B0(void*);
extern "C" void func_00109CD0(void*);
extern "C" void func_00109D60();
extern "C" void func_00109F00(void*, int, void*);
extern "C" void func_00403910(void*, void*);
extern "C" char D_00877120[]; extern "C" char D_00891FA0[]; extern "C" char D_00891FB0[]; extern "C" char D_0087C7C0[];
extern "C" u8 D_00857CD0[];
extern "C" void* D_00872CD8; extern "C" s8 D_00872C48;
extern "C" void* D_00872D88; extern "C" s8 D_00872D50;
extern "C" s32 D_00871FF8; extern "C" void* D_008735EC;
static inline int getv() {
    if (!D_00872CD8) {
        if (!D_00872C48) { TMainTask_Construct(D_00877120); func_00539F80(D_00877120, (void*)func_000E4CE0, D_00891FA0); D_00872C48 = 1; }
        D_00872CD8 = D_00877120;
    }
    return func_000E5540(D_00872CD8, 0xD);
}
extern "C" void TObject_Construct(void*, int);
extern "C" u8 D_00857CA0[];
extern "C" void* func_00403270(char* self, void* a) {
    TObject_Construct(self, getv());
    func_0010BA30(self + 0x20);
    *(void**)(self + 0x1C) = D_00857CA0;
    *(void**)(self + 0x48) = D_00857CD0;
    func_004045B0(self + 0x4C);
    *(u8*)(self + 0x9C) = 0;
    char* s0 = self;
    *(s32*)self = D_00871FF8;
    D_008735EC = self;
    if (self) s0 = self + 0x20;
    if (!D_00872D88) {
        if (!D_00872D50) { func_00109CD0(D_0087C7C0); func_00539F80(D_0087C7C0, (void*)func_00109D60, D_00891FB0); D_00872D50 = 1; }
        D_00872D88 = D_0087C7C0;
    }
    func_00109F00(D_00872D88, 1, s0);
    char* p = self;
    *(s32*)(p + 0x78) = 0;
    *(s32*)(p + 0x64) = 0;
    *(s32*)(p + 0x6C) = 0;
    *(s32*)(p + 0x70) = 0;
    *(s32*)(p + 0x74) = 0;
    *(s32*)(p + 0x68) = 0;
    *(s32*)(p + 0x8C) = 2;
    *(s32*)(p + 0x90) = -1;
    *(s32*)(p + 0x94) = 0;
    *(s32*)(p + 0x98) = 0;
    *(s32*)(p + 0x88) = 0;
    func_00403910(self, a);
    return self;
}
