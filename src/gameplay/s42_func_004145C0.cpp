#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
struct M40 { char pad[0x40]; };
extern "C" f32 D_007F75C0[];
extern "C" void func_001FA490(void* d, void* s);
extern "C" C_0084A2C0 func_001F9D00(void* s);
extern "C" void func_001F9D70(M40* m, C_0084A2C0* v);
extern "C" s32 func_004145C0(void* d, char* a) {
    M40 m;
    func_001FA490(&m, a + 0x240);
    C_0084A2C0 v = func_001F9D00(a + 0x240);
    s32 i = *(s32*)(a + 0x1A0);
    v.y = v.y + D_007F75C0[i * 5];
    func_001F9D70(&m, &v);
    func_001FA490(d, &m);
    return 0;
}
