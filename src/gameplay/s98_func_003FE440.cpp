#include "common.h"
extern "C" void func_001F94C0(void*);
extern "C" void func_001F9760(void*, void*);
extern "C" f32 D_007F5EA4[];
extern "C" u8 D_0084A2C0[];
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0() { func_001F94C0(this); } virtual ~C_0084A2C0() {} };
extern "C" s32 func_003FE440(u8* self, u8* a1) {
    C_0084A2C0 v;
    s32 i = *(s32*)(a1 + 0x1A0);
    v.x = D_007F5EA4[i * 7];
    v.y = D_007F5EA4[i * 7 + 1];
    v.z = D_007F5EA4[i * 7 + 2];
    *(void**)(self + 0xC) = D_0084A2C0;
    func_001F9760(self, &v);
    return 0;
}
