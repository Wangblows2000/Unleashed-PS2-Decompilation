#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_0016DE60(void* self);
extern "C" u8 func_001E7000(void* self, C_0084A2C0* t, f32 f);
extern "C" u8 func_001E70F0(void* self, f32 f) {
    C_0084A2C0 t = func_0016DE60(self);
    return func_001E7000(self, &t, f);
}
