#include "common.h"
struct P8 { s32 a, b; };
class CO_001F46C0_001F4700 { public: CO_001F46C0_001F4700(); ~CO_001F46C0_001F4700(); s32 h; P8 y; };
typedef CO_001F46C0_001F4700 CO;
struct Z { s8 v; };
extern "C" void* D_00872F70;
extern "C" char D_007F26B8[];
extern "C" s32 func_001F5C00();
extern "C" void SquirrelObject_OperatorAssign(void* d, const void* s);
extern "C" CO func_001F5340(void* a, void* b);
extern "C" void sq_pushobject(void* d, P8 y);
extern "C" void sq_call(void* d, s32 a, s32 b, s32 c);
extern "C" s32 func_001F46B0(Z z, void* d, s32 n);
struct Outer {
    void* L; CO a; CO b;
    Outer() {
        L = D_00872F70;
        SquirrelObject_OperatorAssign(&a, (void*)func_001F5C00());
        SquirrelObject_OperatorAssign(&b, &func_001F5340(&a, D_007F26B8));
    }
};
extern "C" void func_003C69F0() {
    Outer o;
    sq_pushobject(o.L, o.b.y);
    sq_pushobject(o.L, o.a.y);
    sq_call(o.L, 1, 1, 1);
    func_001F46B0(Z(), o.L, -1);
}
