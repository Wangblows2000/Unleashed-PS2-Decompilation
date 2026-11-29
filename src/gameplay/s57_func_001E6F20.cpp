#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" int func_001856C0(void*, int);
extern "C" C_0084A2C0 func_000DB420(int, void*);
extern "C" int func_001E6F20(char* s, int a, int b, int c, f32* out) {
    if (func_001856C0(s, 0x30) && *(int*)(s + 0x1130) != 0) {
        func_000DB420(a, s + 0x1270);
        func_000DB420(b, s + 0x1280);
        func_000DB420(c, s + 0x1290);
        *out = *(f32*)(s + 0x12A0);
        return 1;
    }
    return 0;
}
