#include "common.h"
inline void* operator new(unsigned int, void* p) { return p; }
extern "C" { void func_001F94C0(void* p); void func_001F9760(void* p, void* q); }
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0() { func_001F94C0(this); } virtual ~C_0084A2C0() {} };
extern u8 D_007F3414[]; extern u8 D_007F3418[]; extern u8 D_007F341C[];
extern u8 D_0084A2C0[];
extern "C" s32 func_003D58D0(void* self, s32 i) {
    C_0084A2C0 t;
    t.x = *(f32*)(D_007F3414 + i * 28);
    t.y = *(f32*)(D_007F3418 + i * 28);
    t.z = *(f32*)(D_007F341C + i * 28);
    *(void**)((char*)self + 0xC) = D_0084A2C0;
    func_001F9760(self, &t);
    return 0;
}
