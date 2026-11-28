#include "common.h"
struct V16 {
    f32 e[4];
};
extern "C" void func_001F8740(V16* o);
extern "C" void func_001F8840(V16* o, V16* a, u8* self);
extern "C" void func_001F8600(u8* self) {
    V16 r;
    V16 t;
    func_001F8740(&t);
    func_001F8840(&r, &t, self);
    f32* d = (f32*)self;
    d[0] = r.e[0];
    d[1] = r.e[1];
    d[2] = r.e[2];
    d[3] = r.e[3];
}
