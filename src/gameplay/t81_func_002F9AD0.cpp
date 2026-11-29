#include "common.h"
extern "C" void func_001F94C0(void* p);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    virtual ~C_0084A2C0() {}
};
typedef C_0084A2C0 V;
struct E { s32 u0; s32 k; u8 p8[8]; V v; };
struct O { u8 p0[4]; f32 f4; u8 p8[8]; s32 n; u8 p14[0x30 - 0x14]; E e[1]; };
extern "C" V func_000DB420(const V& a, const V& b);
extern "C" V func_002FA090(void* q, s32 k, f32 t);
extern "C" void func_002F9AD0(O* o, void* q) {
    V a;
    V b;
    for (s32 i = 0; i < o->n; i++) {
        char* e = (char*)o + i * 0x20;
        V* v = (V*)(e + 0x40);
        func_000DB420(a, *v);
        func_000DB420(b, func_002FA090(q, *(s32*)(e + 0x34), o->f4));
        func_000DB420(*v, b);
    }
}
