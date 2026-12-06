#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
extern "C" int func_001856C0(void*, int);
extern "C" CVector func_000DB420(int, void*);
extern "C" int func_001E6DA0(char* s, f32* out, int a, int b, int c) {
    if (func_001856C0(s, 0x30) && *(int*)(s + 0x1130) != 0) {
        *out = *(f32*)(s + 0x11F4);
        func_000DB420(a, s + 0x1200);
        func_000DB420(b, s + 0x1210);
        func_000DB420(c, s + 0x1220);
        return 1;
    }
    return 0;
}
