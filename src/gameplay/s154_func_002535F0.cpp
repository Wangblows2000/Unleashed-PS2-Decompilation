#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_000DB420(void*, int);
extern "C" void func_002535F0(char* o, int x) {
    if (*(f32*)(o + 0x18) <= 0.0f) {
        *(unsigned*)(o + 0x14) = 0x80000001u;
        *(int*)(o + 0x18) = 0x3F000000;
        func_000DB420(o + 0x20, x);
    }
}
