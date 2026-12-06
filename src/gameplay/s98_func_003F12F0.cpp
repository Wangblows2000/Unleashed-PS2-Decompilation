#include "common.h"
extern "C" void func_001F94C0(void*);
extern "C" void func_001F9760(void*, void*);
extern "C" f32 D_007F5714[];
extern "C" u8 D_0084A2C0[];
class CVector { public: f32 x, y, z; CVector() { func_001F94C0(this); } virtual ~CVector() {} };
extern "C" s32 func_003F12F0(u8* self, s32 i) {
    CVector v;
    v.x = D_007F5714[i * 5];
    v.y = D_007F5714[i * 5 + 1];
    v.z = D_007F5714[i * 5 + 2];
    *(void**)(self + 0xC) = D_0084A2C0;
    func_001F9760(self, &v);
    return 0;
}
