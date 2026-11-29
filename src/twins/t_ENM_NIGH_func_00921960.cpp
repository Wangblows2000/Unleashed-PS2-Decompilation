#include "common.h"
class C_00866548 { public: f32 x, y, z; C_00866548() {} virtual ~C_00866548() {} };
extern "C" void func_001F9760(C_00866548* v, void* p);
extern "C" f32 func_001F94F0(void* out, C_00866548* v);
extern "C" u8 func_00921960(char* self, char* out, f32 thr) {
    C_00866548 v;
    func_001F9760(&v, self + 0x520);
    v.y = 0.0f;
    *(s32*)(out + 4) = 0;
    f32 r = func_001F94F0(out, &v);
    return thr <= r;
}
