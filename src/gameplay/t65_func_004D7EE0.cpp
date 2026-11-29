#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" void func_001FA490(void* d, const void* s);
struct M { char b[0x40]; M(const M& o) { func_001FA490(this, &o); } };
extern "C" M D_007C2DE0;
extern "C" s32 D_0087F7BC[];
extern "C" s32 D_00804FB8[];
extern "C" u8* func_001F8060();
extern "C" void func_000DBC90(int a, int b, M* m, void* c);
extern "C" C_0084A2C0 func_001F9D00(const M& m);
extern "C" C_0084A2C0 func_000DB420(int a, const C_0084A2C0& v);
extern "C" int func_004D7EE0(u8* self, u8* p) {
    s32 k = D_0087F7BC[0];
    s32 v = *(s32*)(func_001F8060() + 0x50); if (v != k) return 0;
    M m(D_007C2DE0);
    func_000DBC90(*(int*)(self + 0xE8), D_00804FB8[*(int*)(self + 0x5C0)], &m, self + 0x650);
    func_000DB420(*(int*)(p + 0x10), func_001F9D00(m));
    return 1;
}
