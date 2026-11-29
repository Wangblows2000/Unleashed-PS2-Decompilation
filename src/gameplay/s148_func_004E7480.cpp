#include "common.h"
class UnkVirt_004E7480 { public: char pad[0x10]; virtual void v0(); virtual void v1(); };
extern "C" f32 D_00870064;
extern "C" int func_00216E60(char*);
extern "C" void func_00218430(char*);
extern "C" f32 func_0067B168();
extern "C" void func_002184A0(char*, f32, f32, f32);
static inline void h(char* s) {
    if (func_00216E60(s)) {
        func_00218430(s);
        f32 r = func_0067B168();
        func_002184A0(s, 1.1754944e-38f, D_00870064, r);
    }
}
extern "C" void func_004E7480(char* t) {
    if (*(u8*)(t + 0x7B0)) {
        int i = 0;
        do {
            if (i != *(int*)(t + 0x474)) h(t + 0x88 + i * 0x70);
            i++;
        } while (i < 8);
        int k = *(int*)(t + 0x474);
        if (k >= 0) h(t + 0x88 + k * 0x70);
        i = 0;
        do {
            h(t + 0x698 + i * 0x18);
            i++;
        } while (i < 2);
    }
    UnkVirt_004E7480* p = *(UnkVirt_004E7480**)(t + 0x794);
    if (p) p->v1();
}
