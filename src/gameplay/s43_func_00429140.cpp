#include "common.h"
class UnkVirtA_00429140 { public: virtual void v0(); virtual void v1(f32); };
class UnkVirtB_00429140 { public: virtual void v0(); virtual void v1(); };
extern "C" int func_001F8160(int);
extern "C" void func_004291C0(void*, f32);
extern "C" void func_00429140(char* t, f32 f) {
    int p = *(int*)(t + 0x1BC);
    if (p) {
        if (func_001F8160(p)) ((UnkVirtA_00429140*)(t + 0x210))->v1(f);
    } else {
        ((UnkVirtB_00429140*)(t + 0x210))->v1();
    }
    func_004291C0(t, f);
}
