#include "common.h"
struct V16 {
    f32 e[4];
};
extern "C" void func_00517780(V16* o, f32 x, f32 y, f32 z, void* a);
extern "C" void func_001F8AC0(u8* self, f32* a1, void* a2) {
    V16 t;
    func_00517780(&t, a1[0], a1[1], a1[2], a2);
    f32* d = (f32*)self;
    d[0] = t.e[0];
    d[1] = t.e[1];
    d[2] = t.e[2];
    d[3] = t.e[3];
}
