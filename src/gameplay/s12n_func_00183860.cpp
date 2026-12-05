/*
 * func_00183860 -- SLUS_218.46, 0x00183860, 1164 bytes. Names are placeholders.
 * Moves a body (func_0016E550(obj)) along dir for one step dt: temporarily overrides body fields 0x4C/0x50,
 * pushes it with a clamped velocity, measures the travelled distance along dir (refined by func_00201E90),
 * advances pos by that distance, sweeps with func_00211A00 and, on a hit accepted by func_0018D640, calls
 * func_0018CBD0 and returns obj->b240; otherwise clears obj+0x240/0x260/0x280 and returns 0.
 * Vector helpers as in src/gameplay/v14_func_00170EC0.cpp. TENTATIVE: all field meanings.
 */
#include "common.h"
extern "C" void func_001F94C0(void*);
extern "C" void func_001F9760(void*, const void*);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0() { func_001F94C0(this); }
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
typedef C_0084A2C0 V;
struct S12nHit00183860 {
    u8 hit;
    u8 pad1[0xF];
    V n;
    V p;
    u8 pad30[0x10];
    S12nHit00183860() : hit(0), n(0.0f, 1.0f, 0.0f), p(0.0f, 0.0f, 0.0f) {}
};
struct S12nBody00183860 {
    u8 pad0[0x4C];
    f32 f4C;
    f32 f50;
};
struct S12nObj00183860 {
    u8 pad0[0x240];
    u8 b240;
    u8 pad241[0x260 - 0x241];
    V v260;
    u8 pad270[0x280 - 0x270];
    s32 w280;
    u8 pad284[0x478 - 0x284];
    void* p478;
    u8 pad47C[0x4F8 - 0x47C];
    f32 f4F8;
};
extern "C" {
extern f32 D_008711E0;
extern s32 D_00872FAC;
V func_00183250(S12nObj00183860* o);
f32 func_001F9300(const V&, const V&);
V func_0016F6E0(const V&, f32);
S12nBody00183860* func_0016E550(S12nObj00183860* o);
f32 func_00213010(S12nBody00183860* b);
V func_00212FF0(S12nBody00183860* b);
f32 func_00213300(S12nBody00183860* b);
void func_00213310(S12nBody00183860* b, f32 v);
void func_002115A0(S12nBody00183860* b, const V& v);
void func_00213000(S12nBody00183860* b, f32 v);
void func_00212DD0(S12nBody00183860* b, const V& v);
V func_0016FF70(const V&);
f32 func_0018B630(S12nObj00183860* o);
V func_0016F6D0(f32, const V&);
V func_0016F6F0(const V&, f32);
V func_000ED300(const V&, const V&);
V func_000ED2F0(const V&, const V&);
void func_002119A0(S12nBody00183860* b, const V& v);
void func_0020F470(S12nBody00183860* b, f32 dt);
V func_00212E20(S12nBody00183860* b);
s32 func_00201E90(void* w, V* a, V* b, V* c, V* d, s32 m);
void func_001F92E0(V*, const V&);
void func_00211A00(S12nBody00183860* b, S12nHit00183860* h, f32 dt, const V& d, s32 n);
s32 func_0018D640(S12nObj00183860* o, const V& dir, V* n);
void func_0018CBD0(S12nObj00183860* o, V& pos, const V& dir, f32 dt);
}

static inline f32 Min(f32 a, f32 b) {
    return (b < a) ? b : a;
}
static inline f32 Max(f32 a, f32 b) {
    return (a > b) ? a : b;
}

extern "C" s32 func_00183860(S12nObj00183860* obj, V& pos, const V& dir, f32 dt) {
    V vel = func_0016F6E0(dir, Max(-5.0f, Min(func_001F9300(func_00183250(obj), dir), 0.0f)));
    S12nBody00183860* b = func_0016E550(obj);
    f32 s4C = b->f4C;
    f32 s50 = b->f50;
    b->f50 = 1.0f;
    b->f4C = 1.0f;
    f32 r = func_00213010(b);
    V saved = func_00212FF0(b);
    f32 q = func_00213300(b);
    func_00213310(b, 1000000);
    func_002115A0(b, V(0.0f, 2.0f * D_008711E0, 0.0f));
    func_00213000(b, 0.0f);
    func_00212DD0(b, pos);
    func_002119A0(b, func_000ED300(func_0016F6F0(func_0016F6D0(func_0018B630(obj), func_0016FF70(dir)), dt), vel));
    func_0020F470(b, dt);
    f32 dist = Max(0.0f, func_001F9300(func_000ED2F0(pos, func_00212E20(b)), dir));
    {
        V a;
        V c;
        V e(pos);
        V f = func_000ED2F0(pos, func_0016F6D0(dist, dir));
        if (func_00201E90(obj->p478, &a, &c, &e, &f, D_00872FAC)) {
            dist = Max(0.0f, func_001F9300(func_000ED2F0(pos, a), dir));
        }
    }
    obj->f4F8 = dist;
    func_001F92E0(&pos, func_0016F6D0(dist, func_0016FF70(dir)));
    b->f4C = s4C;
    b->f50 = s50;
    S12nHit00183860 hit;
    func_00211A00(b, &hit, dt, func_0016FF70(dir), 1);
    func_00213000(b, r);
    func_002115A0(b, saved);
    func_00213310(b, q);
    if (hit.hit) {
        if (func_0018D640(obj, dir, &hit.n)) {
            func_0018CBD0(obj, pos, dir, dt);
            if (obj->b240) {
                return 1;
            }
        }
        obj->b240 = 0;
        func_001F94C0(&obj->v260);
        obj->w280 = 0;
        return 0;
    }
    return 0;
}
