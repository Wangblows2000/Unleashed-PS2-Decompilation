#include "common.h"
extern "C" void func_001F94C0(void*);
struct CVector_DRAGOON { f32 x, y, z; CVector_DRAGOON() { func_001F94C0(this); } virtual ~CVector_DRAGOON() {} };
struct P { u8 p[0x18]; s32 w18; };
struct S { u8 p[0xE70]; P* pE70; };
extern "C" void func_0098B140(S*, CVector_DRAGOON*, CVector_DRAGOON*, CVector_DRAGOON*, CVector_DRAGOON*);
extern "C" void func_003F9040(P*, CVector_DRAGOON*, CVector_DRAGOON*, CVector_DRAGOON*, CVector_DRAGOON*);
extern "C" void func_003F8F20(P*, f32);
extern "C" void func_0098B060(S* s, f32 dt) {
    CVector_DRAGOON a, b, c, d;
    if (s->pE70->w18 != 0) {
        func_0098B140(s, &a, &b, &c, &d);
        func_003F9040(s->pE70, &a, &b, &c, &d);
        func_003F8F20(s->pE70, dt);
    }
}
