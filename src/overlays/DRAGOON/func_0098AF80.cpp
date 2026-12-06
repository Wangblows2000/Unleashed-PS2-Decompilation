#include "common.h"
extern "C" void func_001F94C0(void*);
struct CVector_DRAGOON { f32 x, y, z; CVector_DRAGOON() { func_001F94C0(this); } virtual ~CVector_DRAGOON() {} };
struct S { u8 p[0xE70]; void* pE70; };
extern "C" void func_0098B140(S*, CVector_DRAGOON*, CVector_DRAGOON*, CVector_DRAGOON*, CVector_DRAGOON*);
extern "C" void func_003F8F70(void*, f32, CVector_DRAGOON*, CVector_DRAGOON*, CVector_DRAGOON*, CVector_DRAGOON*, s32);
extern "C" void func_0098AF80(S* s) {
    CVector_DRAGOON a, b, c, d;
    func_0098B140(s, &a, &b, &c, &d);
    func_003F8F70(s->pE70, 3.0f, &a, &b, &c, &d, 1);
}
