#include "common.h"
class UnkVirt_004174B0 { public: virtual void v0(); virtual void v1(); };
extern "C" u8 D_008581D0[];
extern "C" u8 D_00858200[];
extern "C" void func_0039BD80(void*, int);
extern "C" void func_00277AB0(void*, int);
extern "C" void func_000D6BF0(void*);
extern "C" void* func_004174B0(char* t, s16 flag) {
    if (t) {
        *(void**)(t + 0x1C) = D_008581D0;
        *(void**)(t + 0x48) = D_00858200;
        ((UnkVirt_004174B0*)(t + 0x5A0))->v1();
        ((UnkVirt_004174B0*)(t + 0x6F0))->v1();
        ((UnkVirt_004174B0*)(t + 0x840))->v1();
        func_0039BD80(t + 0x840, -1);
        func_0039BD80(t + 0x6F0, -1);
        func_0039BD80(t + 0x5A0, -1);
        func_00277AB0(t, 0);
        if (flag > 0) func_000D6BF0(t);
    }
    return t;
}
