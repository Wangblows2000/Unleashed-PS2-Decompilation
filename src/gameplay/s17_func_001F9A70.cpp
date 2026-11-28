#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" f32 func_001F9300(void*, void*);
extern "C" C_0084A2C0 func_0016F6E0(f32, void*);
extern "C" C_0084A2C0 func_0016F6D0(f32, C_0084A2C0*);
extern "C" C_0084A2C0 func_000ED2F0(void*, C_0084A2C0*);
extern "C" C_0084A2C0 func_000DB420(void*, C_0084A2C0*);
extern "C" void func_001F9A70(void* a, void* b, void* c) {
    C_0084A2C0 o3 = func_0016F6E0(func_001F9300(b, c), c);
    C_0084A2C0 o2 = func_0016F6D0(2.0f, &o3);
    C_0084A2C0 o1 = func_000ED2F0(b, &o2);
    C_0084A2C0 o0 = func_000DB420(a, &o1);
}
