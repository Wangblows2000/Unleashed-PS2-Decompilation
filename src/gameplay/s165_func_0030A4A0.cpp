#include "common.h"
extern "C" void* func_000D6BD0(u32);
extern "C" void SquirrelObject_Construct(void*);
extern "C" void func_001F5800();
extern "C" void SqVM_Initialize(s32);
extern "C" u8 D_00873318;
extern "C" s32 D_0087331C;
extern "C" s32 D_00873320;
extern "C" void** func_0030A4A0(void** self) {
    void* p;
    if ((p = func_000D6BD0(0x20)) != 0) {
        SquirrelObject_Construct(p);
    }
    *self = p;
    func_001F5800();
    SqVM_Initialize(0);
    D_00873318 = 0;
    D_0087331C = 0;
    D_00873320 = 0;
    return self;
}
