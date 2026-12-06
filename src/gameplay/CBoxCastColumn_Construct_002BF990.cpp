#include "common.h"
extern "C" void func_002BD920(void*);
extern "C" void func_001F94C0(void*);
extern "C" void func_002BDA90(void*, f32, f32, f32);
extern "C" void* func_001FE690(void*);
extern "C" void* Bitset128_ConstructWithBit(void*, int);
extern "C" void* func_001FEE70(void*, void*);
extern "C" void func_002BDB80(void*, void*);
extern u8 D_00852C18[];
extern u8 D_0084A2C0[];
extern f32 D_0087046C;
extern f32 D_00870468;
extern "C" char* CBoxCastColumn_Construct(char* self) {
    func_002BD920(self);
    *(void**)(self + 0xC) = D_00852C18;
    *(void**)(self + 0x1C) = D_0084A2C0;
    func_001F94C0(self + 0x10);
    func_002BDA90(self, D_0087046C, D_0087046C, D_00870468);
    char b1[16];
    char b2[16];
    void* s = func_001FE690(b1);
    void* w = Bitset128_ConstructWithBit(b2, 0x27);
    func_002BDB80(self, func_001FEE70(s, w));
    *(int*)(self + 0x20) = 0;
    return self;
}
/* CBoxCastColumn_Construct was func_002BF990 (address 0x002BF990); evidence: analysis/naming/names.csv */
