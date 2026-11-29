#include "common.h"
extern "C" void func_001F94C0(void* p);
class C_0084A2C0 { public: char pad[0xC]; C_0084A2C0() { func_001F94C0(this); } C_0084A2C0(const C_0084A2C0& o); virtual ~C_0084A2C0() {} };
class UnkVirt_001E39A0 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual f32 v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12();
    virtual void v13(f32 t, s32 a, C_0084A2C0* x, C_0084A2C0* y, C_0084A2C0* z);
};
struct S { char pad[0x114]; void* p114; char p118[0xDC8 - 0x118]; UnkVirt_001E39A0* pDC8; };
extern "C" f32 D_00872F28;
extern "C" s32 func_001856C0(S* s, s32 k);
extern "C" s32 func_00167510(void* o, void** e, f32* out, s32 key);
extern "C" f32 func_00167660(void* e);
extern "C" s32 func_0018F3D0(S* s);
extern "C" C_0084A2C0 func_0018F3E0(S* s);
extern "C" f32 func_001F93A0(const C_0084A2C0& v);
extern "C" C_0084A2C0 func_001F93C0(const C_0084A2C0& v);
extern "C" C_0084A2C0 func_0016F6D0(const C_0084A2C0& v, f32 t);
extern "C" void func_001832D0(S* s, const C_0084A2C0& v);
inline f32 Scale(S* s) {
    void* e;
    f32 sc;
    if (func_00167510(s->p114, &e, &sc, 0x12F)) return sc * func_00167660(e);
    return D_00872F28;
}
extern "C" void func_001E39A0(S* s) {
    if (func_001856C0(s, 0x2A) || func_001856C0(s, 0x2B)) {
        if (s->pDC8) {
            f32 t = s->pDC8->v8();
            C_0084A2C0 a;
            C_0084A2C0 b;
            C_0084A2C0 c;
            s->pDC8->v13(t, 0, &a, &b, &c);
            f32 lim = Scale(s);
            if (func_0018F3D0(s)) {
                bool f = func_001F93A0(func_0018F3E0(s)) > lim;
                if (f) lim = func_001F93A0(func_0018F3E0(s));
            }
            C_0084A2C0 v = func_0016F6D0(func_001F93C0(c), lim);
            func_001832D0(s, v);
        }
    }
}
