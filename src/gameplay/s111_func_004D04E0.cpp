#include "common.h"
class UnkVirt_004D04E0 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(s32); };
extern "C" UnkVirt_004D04E0* func_00109970(void*, s32);
extern "C" void func_001099B0(void*, s32, s32);
extern "C" void func_001F8110(void*);
extern "C" void func_004D05A0(void*, f32);
extern "C" void func_004D04E0(char* s, f32 f) {
    func_00109970(s, 0)->v3(*(s32*)(s + 0x214));
    func_00109970(s, 1)->v3(*(s32*)(s + 0x214));
    *(UnkVirt_004D04E0**)(s + 0x218) = func_00109970(s, 0);
    (*(UnkVirt_004D04E0**)(s + 0x218))->v3(*(s32*)(s + 0x208));
    func_001099B0(s, 2, 0);
    func_001F8110(s);
    *(u8*)(s + 0x1E1) += 1;
    func_004D05A0(s, f);
}
