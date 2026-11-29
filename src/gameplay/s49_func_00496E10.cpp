#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
extern "C" void func_001F9760(void*, void*);
extern "C" char* func_00170A40();
extern "C" void func_0016DE50(char*, void*);
extern "C" void func_001832D0(char*, int);
extern "C" char D_007C2DD0[];
extern "C" void func_00496E10() {
    char* p = func_00170A40();
    if (!*(u8*)(p + 0x145E)) {
        C_0084A2C0 v;
        func_001F9760(&v, p + 0x1320);
        v.y = *(f32*)(p + 0x13F0);
        func_0016DE50(p, &v);
    }
    func_001832D0(p, (int)D_007C2DD0);
}
