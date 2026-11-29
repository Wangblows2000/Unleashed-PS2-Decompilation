#include "common.h"
inline void* operator new(unsigned int, void* p) { return p; }
extern "C" { void func_001F94C0(void* p); void func_001F9760(void* p, void* q); }
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0() { func_001F94C0(this); } virtual ~C_0084A2C0() {} };
extern u8 D_007F3504[]; extern u8 D_007F3508[]; extern u8 D_007F350C[];
extern u8 D_0084A2C0[];
extern "C" s32 func_003D6840(void* self, s32 i) {
    C_0084A2C0 t;
    t.x = *(f32*)(D_007F3504 + i * 24);
    t.y = *(f32*)(D_007F3508 + i * 24);
    t.z = *(f32*)(D_007F350C + i * 24);
    *(void**)((char*)self + 0xC) = D_0084A2C0;
    func_001F9760(self, &t);
    return 0;
}
