#include "common.h"
extern "C" void func_001F94C0(void*);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    virtual ~C_0084A2C0() {}
};
extern "C" C_0084A2C0 func_000DB420(void*, void*);
extern "C" s32 D_00872FB8;
extern "C" s32 func_00201EA0(void*, void*, s32, s32, s32);
struct Z {};
struct Pr { C_0084A2C0 p; C_0084A2C0 q; };
static inline s32 g(void* o, void* p, s32 b, s32 a, Z) { return func_00201EA0(o, p, b, a, D_00872FB8); }
extern "C" s32 func_0018FBD0(char* self, void* o1, void* o2, s32 a, s32 b) {
    Pr l;
    if (g(*(void**)(self + 0x478), &l.p, b, a, Z())) {
        func_000DB420(o1, &l.q);
        func_000DB420(o2, &l.p);
        return 1;
    }
    return 0;
}
