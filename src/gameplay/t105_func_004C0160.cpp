#include "common.h"
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0084A2C0() {}
};
typedef C_0084A2C0 V;
struct M { char b[0x40]; } __attribute__((aligned(16)));
struct Q { f32 x, y, z, w; };
struct W19B { u32 d[4]; };
struct S509 { u32 d[8]; };
extern S509 D_0087C600;
extern W19B D_008984C0;
extern S509* D_00873234;
extern s8 D_00872CEC;
extern "C" void func_002AF3C0(S509*);
extern "C" void func_002AF400();
extern "C" void func_00539F80(S509* m, void (*d)(), W19B* b);
extern "C" void func_002AF780(S509*, s32, M*, void*, s32);
static inline S509* inst() {
    if (!D_00873234) {
        if (!D_00872CEC) {
            func_002AF3C0(&D_0087C600);
            func_00539F80(&D_0087C600, func_002AF400, &D_008984C0);
            D_00872CEC = 1;
        }
        D_00873234 = &D_0087C600;
    }
    return D_00873234;
}
struct O {
    char p0[0xC0]; char xC0[0x1B4 - 0xC0]; void* x1B4; char p1B8[4]; char x1BC[0x265 - 0x1BC]; u8 idx;
    char p266[0x26C - 0x266]; s32 x26C; char p270[4]; s32 x274;
    void func_004C0320();
    void func_004C0400();
};
typedef void (O::*PM)();
extern "C" s32 func_001F8160(void* p);
extern "C" void func_003D7DB0(void* a, s32 b, M* m, void* c);
extern "C" void func_001F8AC0(Q* q, const V& v, s32 n);
extern "C" void func_001F9E80(M* m, const Q& q);
extern "C" V func_001F9D00(void* p);
extern "C" void func_002C5D30(s32 id, V* v, s32 a, s32 b, f32 f);
extern "C" void func_004C0160(O* o) {
    PM tab[2] = { &O::func_004C0320, &O::func_004C0400 };
    (o->*tab[o->idx])();
    if (func_001F8160(o->x1B4) && o->x274 == 0) {
        M m;
        func_003D7DB0(o->x1BC, o->x26C, &m, o->xC0);
        Q q;
        func_001F8AC0(&q, V(1.0f, 0.0f, 0.0f), 0x3FFF);
        func_001F9E80(&m, q);
        func_002AF780(inst(), 0x130, &m, 0, 1);
        o->x274 = 1;
        V b = func_001F9D00(o->xC0);
        func_002C5D30(0xD0AAE, &b, 0, 0, 0.0f);
    }
}
