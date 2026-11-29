#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
struct T12 { int a; f32 b; int c; };
struct V3 { f32 x, y, z; };
extern "C" f32 D_007F8264[];
extern "C" int D_00873668;
extern "C" int func_000D9520(void*);
extern "C" C_0084A2C0 func_001F9D00(void*);
extern "C" int func_00516560(void*, int, f32);
extern "C" void func_0041CD90(int, f32, int, const C_0084A2C0&);
extern "C" void func_0041D8B0(char* self) {
    int s0 = func_000D9520(self);
    V3 v;
    {
        C_0084A2C0 t = func_001F9D00(self + 0xC0);
        v.x = t.x; v.y = t.y; v.z = t.z;
    }
    int idx = *(int*)(self + 0x1A0);
    f32 k = D_007F8264[idx * 3];
    if (!(*(u16*)(self + 4) & 8)) {
        if (func_00516560(&v, s0, k) != 0x10) {
            func_0041CD90(D_00873668, *(f32*)(self + 0x1A4), *(int*)(self + 0x1A0), func_001F9D00(self + 0xC0));
        }
    }
}
