#include "common.h"
extern "C" void func_001FA490(void* d, const void* s);
struct Mtx37E050 { char b[0x40]; Mtx37E050(const Mtx37E050& o) { func_001FA490(this, &o); } };
class C_0084A2C0 { public: f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0084A2C0() {} };
typedef C_0084A2C0 V;
class UnkVirt_0037E050 { public: char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual const Mtx37E050& v24(); };
class Obj37E050 : public UnkVirt_0037E050 { public:
    char p20[0x4B0 - 0x20]; char m4B0[0x520 - 0x4B0]; V m520; char p530[0x594 - 0x530];
    s32 m594; s32 m598; char p59C[0x9D4 - 0x59C]; f32 m9D4; char p9D8[0xA04 - 0x9D8];
    void* mA04; char pA08[0xA20 - 0xA08]; s32 mA20; s32 pA24; s32 mA28; char pA2C[0xA3C - 0xA2C]; s32 mA3C;
    char pA40[0xBF8 - 0xA40]; char mBF8[0xDC4 - 0xBF8]; char mDC4[4]; };
struct Res37E050 { char p[0x30]; f32 f30; };
extern "C" void func_000D9530(void* p);
extern "C" void func_00388EE0(void* p);
extern "C" s32 func_0039CC40(s32 a);
extern "C" V func_001F9D00(const Mtx37E050& m);
extern "C" V func_001F9CF0(const Mtx37E050& m);
extern "C" V func_0016F6D0(const V& v, f32 f);
extern "C" V func_000ED300(const V& a, const V& b);
extern "C" void func_001F9D70(Mtx37E050* m, const V& v);
extern "C" void func_000D98A0(Mtx37E050* m, s32 a, s32 b, u32 c, s32 d, s32 e);
extern "C" void func_002F39F0(void* p);
extern "C" f32 func_00278A40(Obj37E050* o);
extern "C" Res37E050* func_002EDED0();
extern "C" void func_0041BD50(void* p, const V& v, f32 a, f32 b);
extern "C" void func_0037E050(Obj37E050* o) {
    if (!o->mA20 || !o->mA28) return;
    func_000D9530(o->m4B0);
    func_00388EE0(o->mDC4);
    Mtx37E050 m(o->v24());
    if (func_0039CC40(o->m594) == 4) {
        V a = func_001F9D00(m);
        func_001F9D70(&m, func_000ED300(a, func_0016F6D0(func_001F9CF0(m), 0.5f)));
    }
    func_000D98A0(&m, o->m598, o->m594, 0x80000000, 0, 1);
    if (o->mA3C) func_002F39F0(o->mA04);
    f32 x = func_00278A40(o);
    f32 y = func_002EDED0()->f30;
    func_0041BD50(o->mBF8, func_000ED300(o->m520, V(0.0f, 1.8f * o->m9D4, 0.0f)), x, y);
}
