#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_0016DE60(void*);
extern "C" u8 func_001D8230(void*, C_0084A2C0&, f32);
extern "C" u8 func_001D81D0(void* a, f32 v) {
    C_0084A2C0 t = func_0016DE60(a);
    return func_001D8230(a, t, v);
}
