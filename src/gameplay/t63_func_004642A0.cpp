#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_001F9D00(const void*);
extern "C" C_0084A2C0 func_001F9C80(const void*);
extern "C" C_0084A2C0 func_001F93C0(const C_0084A2C0&);
extern "C" C_0084A2C0 func_0016F6D0(const C_0084A2C0&, f32);
extern "C" C_0084A2C0 func_000ED300(const C_0084A2C0&, const C_0084A2C0&);
extern "C" void func_0035C2E0(void* p, const C_0084A2C0& a, const C_0084A2C0& b, f32 x, f32 y, f32 z);
extern "C" void func_004642A0(char* o) {
    C_0084A2C0 a = func_001F9D00(o + 0xC0);
    C_0084A2C0 e = func_000ED300(a, func_0016F6D0(func_001F93C0(func_001F9C80(o + 0xC0)), *(f32*)(o + 0x1A8)));
    func_0035C2E0(o + 0x210, a, e, *(f32*)(o + 0x1A0), *(f32*)(o + 0x1A4), 0.0f);
    *(u8*)(o + 0x260) = 0;
}
