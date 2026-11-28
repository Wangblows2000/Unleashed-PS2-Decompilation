#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_002791F0(void*);
extern "C" u8 func_002AEE70(int, f32, f32, f32, C_0084A2C0*);
extern "C" u8 func_00278970(char* self, f32 a, f32 b, f32 c) {
    if (*(int*)(self + 0xD8)) {
        C_0084A2C0 t = func_002791F0(self);
        return func_002AEE70(*(int*)(self + 0xD8), a, c, b, &t);
    }
    return 0;
}
