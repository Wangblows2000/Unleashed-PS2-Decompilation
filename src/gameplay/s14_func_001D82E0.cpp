#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_0016DE60(void*);
extern "C" s32 func_001D8350(void*, s32, C_0084A2C0*, s32);
extern "C" u8 func_001D82E0(void* self, s32 a, s32 b) {
    C_0084A2C0 t = func_0016DE60(self);
    return func_001D8350(self, a, &t, b);
}
