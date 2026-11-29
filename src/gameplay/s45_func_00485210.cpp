#include "common.h"
extern "C" f32 D_007FE7D8[];
extern "C" u8 D_0084A2C0[];
extern "C" void func_001F94C0(void* p);
extern "C" void func_001F9760(void* d, void* s);
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0() { func_001F94C0(this); } virtual ~C_0084A2C0() {} };
extern "C" s32 func_00485210(char* self, s32 i) {
    C_0084A2C0 v;
    f32 f = D_007FE7D8[i * 8];
    v.x = f;
    v.y = f;
    v.z = f;
    *(void**)(self + 0xC) = D_0084A2C0;
    func_001F9760(self, &v);
    return 0;
}
