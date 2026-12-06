#include "common.h"
extern "C" void TObject_Construct(void* p, void* a);
extern "C" void __construct_array(void* p, void* c, void* d, u32 sz, u32 n);
extern "C" void func_0047E810();
extern "C" void func_0047E870();
extern "C" void func_000FD090(void* p);
extern "C" void func_000E5580(void* p, s32 n);
extern "C" u8 D_0085A520[];
extern "C" s32 D_00872400;
extern "C" void* D_00873800;
extern "C" s32 D_00873810;
extern "C" u8 D_00873814;
extern "C" f32 D_00898000[];
extern "C" char* CExpUpOrb_Construct(char* self, void* a) {
    TObject_Construct(self, a);
    *(void**)(self + 0x1C) = D_0085A520;
    __construct_array(self + 0x20, (void*)func_0047E810, (void*)func_0047E870, 0x158, 0x20);
    func_000FD090(self + 0x2B20);
    *(s32*)self = D_00872400;
    D_00873800 = self;
    for (int i = 0; i < 20; i++) {
        D_00898000[i] = 1.0f - 0.00248f * (f32)(i * 20);
    }
    D_00873810 = 0;
    *(s32*)(self + 0x2B4C) = 0;
    D_00873814 = 1;
    func_000E5580(self, 4);
    return self;
}
/* CExpUpOrb_Construct was func_0047DBB0 (address 0x0047DBB0); evidence: analysis/naming/names.csv */
