#include "common.h"
extern "C" void func_001F94C0(void* p);
extern "C" void func_001F9760(void* a, void* b);
extern "C" f32 D_008702E8;
extern "C" f32 D_0087082C;
extern "C" u8 D_0084A2C0[];
class C_0084A2C0 {
public:
    f32 x, y, z;
    virtual ~C_0084A2C0() {}
    C_0084A2C0() { func_001F94C0(this); }
};
extern "C" s32 func_004DFE50(u8* self, u8* src) {
    C_0084A2C0 t;
    t.x = 0.5f * *(f32*)(src + 0x1A0);
    t.y = D_008702E8;
    t.z = D_0087082C;
    *(void**)(self + 0xC) = D_0084A2C0;
    func_001F9760(self, &t);
    return 0;
}
