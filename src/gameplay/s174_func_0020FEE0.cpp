#include "common.h"
struct V4 { int x, y, z, w; };
struct P { char pad[0x10]; s8 b10; char pad2[7]; s8 b18; };
struct S { char pad[0x28]; P* p28; };
extern "C" void* func_00210000(void* q);
extern "C" void func_0020FF60(void* o, S* s, V4* out);
inline void* getQ(P* p) {
    if (p->b18 == 1) return (char*)p + p->b10;
    return 0;
}
extern "C" void func_0020FEE0(void* self, V4* out, S* s) {
    out->x = out->y = out->z = out->w = 0;
    void* q = getQ(s->p28);
    if (q) func_0020FF60(func_00210000(q), s, out);
}
