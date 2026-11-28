#include "common.h"
struct S32Blk { s32 w[18]; };
extern "C" void func_00265B20(void*, s32, s32, s32);
extern "C" void* func_000D6BD0(unsigned int);
inline void* operator new(unsigned int n) { return func_000D6BD0(n); }
class CC_00358350 { public: char pad[0x210]; CC_00358350(void*); };
extern "C" CC_00358350* func_00358290(s32 a) {
    S32Blk b;
    func_00265B20(&b, 0x48, 0x10030007, a);
    ((f32*)&b)[13] = 90.0f;
    b.w[11] = 0;
    b.w[14] = 1;
    b.w[12] = 0;
    b.w[15] = 0;
    b.w[16] = 0;
    b.w[17] = 0;
    return new CC_00358350(&b);
}
