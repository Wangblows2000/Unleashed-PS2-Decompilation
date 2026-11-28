#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0() {} virtual ~C_0084A2C0() {} };
extern "C" void func_001F9760(C_0084A2C0* v, void* p);
extern "C" f32 func_001F94F0(void* out, C_0084A2C0* v);
extern "C" u8 func_0037E670(char* self, char* out, f32 thr) {
    C_0084A2C0 v;
    func_001F9760(&v, self + 0x520);
    v.y = 0.0f;
    *(s32*)(out + 4) = 0;
    f32 r = func_001F94F0(out, &v);
    return thr <= r;
}
