#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
struct M { char b[0x40]; };
extern "C" void func_001EF2E0(M* o, s32 a);
extern "C" void func_001FA620(void* self, M* m, C_0084A2C0* v);
extern "C" s32 func_0016E680(void* self, char* a1) {
    M m; func_001EF2E0(&m, *(s32*)(a1 + 0xD0));
    C_0084A2C0 v(0.0f, 0.0f, 1.0f);
    func_001FA620(self, &m, &v);
    return 0;
}
