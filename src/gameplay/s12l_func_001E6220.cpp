#include "common.h"
class Cnt {
public:
    long use;
    long weak;
    virtual void v0();
    virtual void dispose();
    virtual void destroy();
    void addref() { use++; }
    void weakrel() { if (--weak == 0) destroy(); }
    void release() { if (--use == 0) { dispose(); weakrel(); } }
};
struct SC {
    Cnt* pi;
    SC(const SC& r) : pi(r.pi) { if (pi) pi->addref(); }
    ~SC() { if (pi) pi->release(); }
    SC& operator=(const SC& r) {
        Cnt* t = r.pi;
        if (t != pi) {
            if (t) t->addref();
            if (pi) pi->release();
            pi = t;
        }
        return *this;
    }
};
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(); C_0084A2C0(const C_0084A2C0& o); virtual ~C_0084A2C0() {} };
extern "C" void func_001F94C0(C_0084A2C0*);
extern "C" void func_001F9760(C_0084A2C0*, const C_0084A2C0*);
inline C_0084A2C0::C_0084A2C0() { func_001F94C0(this); }
inline C_0084A2C0::C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
class UnkVirt_001E6220 {
public:
    virtual void s0(); virtual u32 s1(); virtual void s2(); virtual void s3(); virtual void s4(); virtual void s5();
    virtual f32 s6(f32, C_0084A2C0*); virtual void s7(); virtual f32 s8(); virtual void s9(f32); virtual f32 s10(u32);
    virtual void s11(); virtual void s12(); virtual void s13(u32, f32, C_0084A2C0*, C_0084A2C0*, C_0084A2C0*);
};
typedef UnkVirt_001E6220 Y;
struct SPY { Y* px; SC pn; };
struct X { char pad[0x10]; SPY sp; };
struct SPX { X* px; SC pn; };
struct Out { s32 key; f32 f; SPY sp; };
extern "C" SPX func_001E8950(void);
extern "C" u8 InvokeTargetByIdWithFileLine(void*, const char*, s32, s32, SPX);
extern "C" u8 func_001D7D80(char*, s32*, C_0084A2C0*, f32);
extern "C" const char D_007BDD00[];
static inline void assign(Out* o, s32 key, SPX& s) {
    o->key = key;
    X* x = s.px;
    o->sp.px = x->sp.px;
    o->sp.pn = x->sp.pn;
}
extern "C" void func_001E6220(char* self, s32 key, Out* out, f32 f) {
    SPX sp = func_001E8950();
    if (InvokeTargetByIdWithFileLine(*(char**)(self + 0xD0) + 0x20, D_007BDD00, 0x225B, key, sp)) {
        assign(out, key, sp);
        out->f = f + *(f32*)(self + 0xDD4);
        out->sp.px->s9(out->f);
        u32 n = out->sp.px->s1() >> 1;
        f32 a = out->sp.px->s10(n);
        f32 b = out->sp.px->s8();
        if (b < 0.0f || a <= b) {
            C_0084A2C0 v0;
            C_0084A2C0 v1;
            C_0084A2C0 v2;
            out->sp.px->s13(n, b, &v0, &v1, &v2);
            if (func_001D7D80(self, &key, &C_0084A2C0(v0), 10.0f)) {
                if (InvokeTargetByIdWithFileLine(*(char**)(self + 0xD0) + 0x20, D_007BDD00, 0x2270, key, sp)) {
                    assign(out, key, sp);
                    out->f = sp.px->sp.px->s6(1.0f, &v0);
                    out->sp.px->s9(out->f);
                }
            }
        } else {
            out->f = out->sp.px->s8();
        }
    }
}
