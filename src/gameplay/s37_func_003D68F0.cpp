#include "common.h"
extern "C" void func_001F94C0(void* a);
extern "C" void func_001F9760(void* a, void* b);
struct T6 { f32 f[6]; };
extern "C" T6 D_007F3510[];
extern "C" u8 D_0084A2C0[];
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0() { func_001F94C0(this); } virtual ~C_0084A2C0() {} };
extern "C" int func_003D68F0(char* self, int idx) {
    C_0084A2C0 v;
    v.x = 0.0f;
    v.z = 0.0f;
    v.y = D_007F3510[idx].f[0];
    *(void**)(self + 0xC) = D_0084A2C0;
    func_001F9760(self, &v);
    return 0;
}
