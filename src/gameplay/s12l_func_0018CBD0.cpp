#include "common.h"
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0();
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    C_0084A2C0(const C_0084A2C0& o);
    virtual ~C_0084A2C0() {}
};
typedef C_0084A2C0 V;
extern "C" void func_001F94C0(V*);
extern "C" void func_001F9760(V*, const V*);
inline C_0084A2C0::C_0084A2C0() { func_001F94C0(this); }
inline C_0084A2C0::C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
struct M { f32 m[16]; };
extern "C" const V D_007C2DD0;
struct Slot {
    u8 flag;
    char pad[0xF];
    V a;
    V b;
    s32 c;
    char pad2[0xC];
    Slot() : flag(0), a(0.0f, 1.0f, 0.0f), b(D_007C2DD0), c(0) {}
};
extern "C" const V D_007C2DD0;
extern "C" f32 fabsf(f32);
extern "C" f32 func_001F9300(const V*, const V*);
extern "C" V func_0016E680(char*);
extern "C" V func_001F9310(const V*, const V*);
extern "C" V func_001F93C0(V*);
extern "C" void Vec3_Normalize(V*);
extern "C" V func_000DB420(V*, const V*);
extern "C" void func_001F9B10(M*, const V*, const V*, const V*);
extern "C" M func_001FA0F0(M*);
extern "C" void func_0018BF80(char*, s32, V*, V*, M*);
extern "C" void func_0018C4C0(char*, s32, V*, V*, M*);
extern "C" s32 func_0018D640(char*, V*, V*);
extern "C" void func_0018CA00(char*, s32, f32);
static inline void setSlot(char* self, const Slot& t) {
    *(u64*)(self + 0xD60) |= 0x200000;
    *(u8*)(self + 0xC20) = t.flag;
    func_000DB420((V*)(self + 0xC30), &t.a);
    func_000DB420((V*)(self + 0xC40), &t.b);
    *(s32*)(self + 0xC50) = t.c;
}
static inline bool chk(char* self, V* dir, s32 i) {
    Slot* s = (Slot*)(self + 0xC20) + i;
    return s->flag && func_0018D640(self, dir, &s->a);
}
extern "C" void func_0018CBD0(char* self, V* p, V* dir, f32 f) {
    M m;
    V pos(*p);
    bool nv = fabsf(func_001F9300(dir, &V(0.0f, 1.0f, 0.0f))) > 0.99f;
    if (nv) {
        V a = func_0016E680(self);
        V c = func_001F9310(&a, dir);
        func_001F93C0(&c);
        func_000DB420(&a, &func_001F9310(dir, &c));
        func_001F9B10(&m, &c, dir, &a);
        func_001FA0F0(&m);
    } else {
        V b = func_001F9310(dir, &V(0.0f, 1.0f, 0.0f));
        Vec3_Normalize(&b);
        V a;
        func_000DB420(&a, &func_001F9310(dir, &b));
        func_001F9B10(&m, &b, dir, &a);
        func_001FA0F0(&m);
    }
    func_0018BF80(self, 0x15, &pos, dir, &m);
    if (*(u8*)(self + 0xC20)) if (func_0018D640(self, dir, (V*)(self + 0xC30))) { func_0018CA00(self, 0x15, f); return; }
    func_0018C4C0(self, 0x16, p, dir, &m);
    if (*(u8*)(self + 0xC60)) if (func_0018D640(self, dir, (V*)(self + 0xC70))) { func_0018CA00(self, 0x16, f); return; }
    func_0018C4C0(self, 0x17, p, dir, &m);
    if (*(u8*)(self + 0xCA0)) if (func_0018D640(self, dir, (V*)(self + 0xCB0))) { func_0018CA00(self, 0x17, f); return; }
    func_0018C4C0(self, 0x18, p, dir, &m);
    if (*(u8*)(self + 0xCE0)) if (func_0018D640(self, dir, (V*)(self + 0xCF0))) { func_0018CA00(self, 0x18, f); return; }
    func_0018C4C0(self, 0x19, p, dir, &m);
    if (*(u8*)(self + 0xD20)) if (func_0018D640(self, dir, (V*)(self + 0xD30))) { func_0018CA00(self, 0x19, f); return; }
    setSlot(self, Slot());
    func_0018CA00(self, 0x15, f);
}
