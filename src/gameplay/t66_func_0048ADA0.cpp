#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
struct A48ADA0 { f32 m[16]; };
struct P48ADA0 { f32 x, y, z; P48ADA0(const C_0084A2C0& c) : x(c.x), y(c.y), z(c.z) {} };
extern "C" A48ADA0 func_001FA500(void* a, void* b);
extern "C" C_0084A2C0 func_001F9D00(const A48ADA0& a);
extern "C" s32 func_002C5D30(s32 id, P48ADA0* v, s32 a, s32 b, f32 f);
extern "C" s32 func_002C5C30(s32 id, s32 a, s32 b, s32 c);
struct O48ADA0 { char pad[0x360]; char m360[0x40]; char m3A0[0xB8]; s32 id[4]; s32 f468[5]; s32 f47C; };
extern "C" s32 func_0048ADA0(O48ADA0* self, s32 i) {
    int j = i << 2;
    s32* p = (s32*)(j + (int)self + 0x458);
    if (*p == -1 || !self->f47C) return -1;
    if (*(s32*)(j + (int)self + 0x468)) {
        P48ADA0 q = func_001F9D00(func_001FA500(self->m360, self->m3A0));
        return func_002C5D30(*p, &q, 0, 0, 120.0f);
    }
    return func_002C5C30(*p, 0, 0, 0);
}
