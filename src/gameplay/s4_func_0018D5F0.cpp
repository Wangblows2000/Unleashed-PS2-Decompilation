#include "common.h"
class UnkVirt_0018D5F0 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); char pad[0x680 - 4 - 0]; };
struct Dummy {};
extern "C" void func_0016E2C0(void*);
extern "C" void func_0018D5F0(UnkVirt_0018D5F0* a) {
    if (*(int*)((char*)a + 0x688)) {
        func_0016E2C0(a);
        a->v6();
    }
}
