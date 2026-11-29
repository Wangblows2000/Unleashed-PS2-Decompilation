#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
extern "C" void* func_00364F90();
extern "C" int func_0036CE50(void*);
extern "C" int func_0010D330(void*);
extern "C" int func_003770A0(void*);
extern "C" int func_00367F00(void*, int);
extern "C" int func_001F8300(C_0084A2C0*, void*);
extern "C" void* func_0042D1F0();
extern "C" void func_0042D560(void*, int);
extern "C" void* D_0087F7B0[];
extern "C" void func_004A9160(char* s) {
    C_0084A2C0 v(*(f32*)(s + 0x19C), *(f32*)(s + 0x1A0), *(f32*)(s + 0x1A4));
    if (*(u8*)(s + 0x1B0)) return;
    int m = *(int*)(s + 0x1AC);
    if (m == 1) {
        if (func_0036CE50(func_00364F90())) return;
    } else if (m == 2) {
        if (func_0036CE50(func_00364F90()) != 1) return;
    } else if (m == 3) {
        int found;
        if (!func_0010D330(D_0087F7B0)) {
            found = 0;
        } else {
            int i = 0;
            goto test;
        body:
            if (i != func_003770A0(D_0087F7B0[0])) {
                if (func_00367F00(func_00364F90(), i)) { found = 1; goto out; }
            }
            i++;
        test:
            if (i < 7) goto body;
            found = 0;
        out:;
        }
        if (!found) return;
    }
call:
    if (func_001F8300(&v, s + 0xC0)) {
        func_0042D560(func_0042D1F0(), *(s16*)(s + 0x1A8));
        *(u8*)(s + 0x1B0) = 1;
    }
}
