#include "common.h"
struct P8 { s32 a, b; };
struct Ref { s32 h; P8 v; };
class CO_001F46C0_001F4700 { public: char pad[12]; CO_001F46C0_001F4700(); ~CO_001F46C0_001F4700(); };
extern "C" void* D_00872F70;
extern "C" void func_0011AAD0(void* o, P8 p);
extern "C" void func_00118F20(void* o);
extern "C" s32 func_0011AD00(void* o, s32 a, s32 b, s32 c);
extern "C" void func_00119B60(void* o, s32 n);
extern "C" void func_001F48E0(CO_001F46C0_001F4700* r, s32 i);
extern "C" void func_001F4770(void* out, CO_001F46C0_001F4700* r);
extern "C" s32 func_001F5A30(void* out, Ref* b, Ref* c) {
    CO_001F46C0_001F4700 r;
    func_0011AAD0(D_00872F70, b->v);
    if (c) func_0011AAD0(D_00872F70, c->v);
    else func_00118F20(D_00872F70);
    if (func_0011AD00(D_00872F70, 1, 1, 1) >= 0) {
        func_001F48E0(&r, -1);
        func_00119B60(D_00872F70, 2);
        func_001F4770(out, &r);
        return 0;
    } else {
        func_00119B60(D_00872F70, 1);
    }
}
