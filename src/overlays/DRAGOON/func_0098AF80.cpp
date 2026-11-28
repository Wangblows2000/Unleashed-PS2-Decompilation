#include "common.h"
extern "C" void func_001F94C0(void*);
struct C_0086E170 { f32 x, y, z; C_0086E170() { func_001F94C0(this); } virtual ~C_0086E170() {} };
struct S { u8 p[0xE70]; void* pE70; };
extern "C" void func_0098B140(S*, C_0086E170*, C_0086E170*, C_0086E170*, C_0086E170*);
extern "C" void func_003F8F70(void*, f32, C_0086E170*, C_0086E170*, C_0086E170*, C_0086E170*, s32);
extern "C" void func_0098AF80(S* s) {
    C_0086E170 a, b, c, d;
    func_0098B140(s, &a, &b, &c, &d);
    func_003F8F70(s->pE70, 3.0f, &a, &b, &c, &d, 1);
}
