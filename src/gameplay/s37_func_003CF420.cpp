#include "common.h"
extern "C" void func_001F94C0(void* a);
extern "C" void func_001F9760(void* a, void* b);
extern "C" f32 D_007F2FB4[];
extern "C" f32 D_007F2FB8[];
extern "C" f32 D_007F2FBC[];
extern "C" u8 D_0084A2C0[];
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0() { func_001F94C0(this); } virtual ~C_0084A2C0() {} };
extern "C" int func_003CF420(char* self) {
    C_0084A2C0 v;
    v.x = D_007F2FB4[0];
    v.y = D_007F2FB8[0];
    v.z = D_007F2FBC[0];
    *(void**)(self + 0xC) = D_0084A2C0;
    func_001F9760(self, &v);
    return 0;
}
