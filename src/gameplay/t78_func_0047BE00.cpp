#include "common.h"
extern "C" void CsdmRCPtr_Assign(void* d, const void* s);
extern "C" void func_000FEAD0(void* d, const void* s);
struct V3_0047BE00 { f32 x, y, z; };
struct A_0047BE00 { char b[8]; A_0047BE00& operator=(const A_0047BE00& o) { CsdmRCPtr_Assign(this, &o); return *this; } };
struct B_0047BE00 { char b[0xC]; B_0047BE00& operator=(const B_0047BE00& o) { func_000FEAD0(this, &o); return *this; } };
struct S_0047BE00 {
    int a0, a4, a8, aC, a10;
    A_0047BE00 m14;
    B_0047BE00 m1C, m28;
    V3_0047BE00 v34;
    B_0047BE00 m40, m4C, m58, m64, m70, m7C;
    int a88, a8C;
    u8 b90;
};
extern "C" S_0047BE00* func_0047BE00(S_0047BE00* d, const S_0047BE00* s) {
    *d = *s;
    return d;
}
