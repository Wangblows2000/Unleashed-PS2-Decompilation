#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0() {} virtual ~C_0084A2C0() {} };
struct M { char b[0x40]; M& operator=(const M& o); };
extern "C" void func_001FA490(void*, const void*);
inline M& M::operator=(const M& o) { func_001FA490(this, &o); return *this; }
extern "C" void func_001F8A30(M*, void*);
extern "C" C_0084A2C0 func_001DA790(M*, void*);
extern "C" f32 func_0067B4B8(f32, f32);
extern "C" void func_001EF2A0(void*, void*);
extern "C" C_0084A2C0 func_001F9D00(M*);
extern "C" void func_001F9D70(M*, const C_0084A2C0&);
extern char D_00880F30[];
extern f32 D_00870320;
extern "C" int func_0024FBB0(char* p, char* q) {
    M m;
    func_001F8A30(&m, q + 0x10);
    C_0084A2C0 v = func_001DA790(&m, D_00880F30);
    f32 r = func_0067B4B8(-v.z, v.x);
    *(int*)(p + 0x3CC) = (int)(D_00870320 * r) + 0x4000;
    func_001EF2A0(p, q + 0x10);
    M t2;
    t2 = *(M*)(p + 0x80);
    func_001F9D70(&m, func_001F9D00(&t2));
    *(M*)(p + 0x80) = m;
    return 1;
}
