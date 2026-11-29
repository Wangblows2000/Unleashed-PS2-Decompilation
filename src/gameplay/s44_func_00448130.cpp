#include "common.h"
extern "C" void func_001F94C0(void*);
extern "C" void func_001F9760(void*, void*);
extern "C" u8 D_0084A2C0[];
extern "C" f32 D_007FAC28[];
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    virtual ~C_0084A2C0() {}
};
extern "C" s32 func_00448130(void* self, s32 idx) {
    C_0084A2C0 v;
    f32 f = D_007FAC28[idx << 2];
    v.x = f;
    v.y = f;
    v.z = f;
    *(void**)((char*)self + 0xC) = D_0084A2C0;
    func_001F9760(self, &v);
    return 0;
}
