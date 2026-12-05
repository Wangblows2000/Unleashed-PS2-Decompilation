#include "common.h"
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0();
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0084A2C0() {}
};
typedef C_0084A2C0 V;
extern "C" void func_001F94C0(V*);
inline C_0084A2C0::C_0084A2C0() { func_001F94C0(this); }
struct Q { f32 v[4]; Q(); Q(const Q&); };
struct M { f32 m[16]; M(); M(const M&); };
class UnkVirt_0042DC30 {
public:
    virtual void s0(); virtual void s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5();
    virtual void s6(); virtual void s7(); virtual void s8(); virtual void s9(); virtual void s10(); virtual void s11(s32);
};
extern f32 D_00872054;
extern f32 D_00872058;
extern f32 D_0087205C;
extern f32 D_00872060;
extern f32 D_00872064;
extern f32 D_00872068;
extern f32 D_0087206C;
extern f32 D_00872070;
extern f32 D_00872074;
extern f32 D_00872078;
extern f32 D_0087207C;
extern f32 D_00872080;
extern f32 D_00872084;
extern f32 D_00872088;
extern f32 D_00872090;
extern f32 D_0087208C;
extern f32 D_00872094;
extern f32 D_00873684;
extern "C" void* func_00170A40(void*);
extern "C" s32 func_00167510(void*, s32*, f32*, s32);
extern "C" f32 func_00167660(s32);
extern "C" void func_001E6A60(void*, V*, V*, V*, f32*, f32*);
extern "C" Q func_001F8BE0(const V*, const V*);
extern "C" void func_00184130(void*, Q*);
extern "C" void func_001F8790(Q*);
extern "C" M func_001F8A30(const Q*);
extern "C" V func_001FA590(const M*, const V*);
extern "C" void func_001859B0(void*, const V*);
static inline f32 getv(void* tbl, s32 id) {
    s32 k;
    f32 v;
    if (func_00167510(tbl, &k, &v, id)) return v * func_00167660(k);
    return D_00873684;
}
extern "C" void func_0042DC30(UnkVirt_0042DC30* self) {
    f32 f1;
    f32 f2;
    void* o = func_00170A40(self);
    void* tbl = *(void**)((char*)o + 0x4AC);
    D_00872054 = getv(tbl, 0x80);
    D_00872058 = getv(tbl, 0x81);
    D_0087205C = getv(tbl, 0x82);
    D_00872060 = getv(tbl, 0x83);
    D_00872064 = getv(tbl, 0x84);
    D_00872068 = getv(tbl, 0x85);
    D_0087206C = getv(tbl, 0x86);
    D_00872070 = getv(tbl, 0x87);
    D_00872074 = getv(tbl, 0x88);
    D_00872078 = getv(tbl, 0x89);
    D_0087207C = getv(tbl, 0x8A);
    D_00872080 = getv(tbl, 0x8B);
    D_00872084 = getv(tbl, 0x8C);
    D_00872088 = getv(tbl, 0x8D);
    D_00872090 = getv(tbl, 0x8E);
    D_0087208C = getv(tbl, 0x8F);
    D_00872094 = getv(tbl, 0x90);
    *((u8*)self + 0xC9) = 0;
    self->s11(1);
    V a;
    V b;
    V c;
    func_001E6A60(o, &a, &b, &c, &f1, &f2);
    Q q = func_001F8BE0(&V(0.0f, 1.0f, 0.0f), &b);
    func_00184130(o, &q);
    func_001F8790(&q);
    func_001859B0(o, &func_001FA590(&func_001F8A30(&q), &c));
}
