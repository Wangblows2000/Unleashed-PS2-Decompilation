#include "common.h"
extern "C" void func_001FA490(void* d, const void* s);
struct M { f32 v[16]; M(const M& s) { func_001FA490(this, &s); } } __attribute__((aligned(16)));
struct Ba { char pad[0x20]; };
struct Bb { s32 x; };
struct O : Ba, Bb {};
struct S {
    s32 a0, a1, a2, a3, a4, a5, a6;
    s8 b0, b1, b2, b3, b4;
    u8 c0;
    struct { u8 x, y; } c1;
    s32 d;
    M m;
    s32 e;
};
extern "C" {
void func_002F71D0(void* g, s32 n, Bb* p);
void func_002F72F0(void* g, s32 n, void* p);
void func_002F7B60(void* g, void* h, s32 a, f32 f, s32 b);
extern char* D_008730C4;
void func_002513B0(O* o, s32 a, s32 b, s32 c, s32 d, f32 f) {
    char* g = D_008730C4 + 0x2370;
    func_002F71D0(g, 1, o);
    func_002F72F0(g, 1, D_008730C4);
    S s = *(S*)(D_008730C4 + 0x2640);
    *(s32*)(D_008730C4 + 0x2AA4) = c;
    *(s32*)(D_008730C4 + 0x2AA8) = d;
    func_002F7B60(g, D_008730C4, a, f, b);
    func_002F71D0(g, 0, o);
}
}
