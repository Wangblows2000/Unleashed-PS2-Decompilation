#include "common.h"
extern "C" void func_001F94C0(void*);
class CVector { public: f32 x, y, z; CVector() { func_001F94C0(this); } virtual ~CVector() {} };
class CMessage { public: s32 a; char pad[8]; CMessage() { a = 0; } virtual ~CMessage() {} };
class Message_MsgIsBoost : public CMessage { public: u8 r; Message_MsgIsBoost() { r = 0; } virtual ~Message_MsgIsBoost() {} };
#define V4(n) virtual void n##0(); virtual void n##1(); virtual void n##2(); virtual void n##3();
class UnkVirt_00446880 {
public:
    char pad[0x1C];
    V4(a) V4(b) V4(c) V4(d) V4(e) V4(f) V4(g) V4(h) V4(i) V4(j)
    virtual void k0(); virtual void k1();
    virtual void query(Message_MsgIsBoost* o);
};
struct Q { f32 x, y, z, w; Q& operator=(const Q& o) { x = o.x; y = o.y; z = o.z; w = o.w; return *this; } };
struct M44 { f32 m[16]; };
struct S446880 {
    void* h;
    char pad4[0xC];
    CVector v10;
    f32 f20;
    char pad24[4];
    f32 f28;
    char pad2C[4];
    CVector v30;
    CVector v40;
    CVector v50;
    Q q60;
    char pad70[4];
    f32 f74;
    f32 f78;
    char pad7C[4];
    s32 f80;
    char pad84[0xAC - 0x84];
    s32 fAC;
    char padB0[0xEC - 0xB0];
    s32 fEC;
    s32 fF0;
};
extern "C" s32 D_00872F48;
extern "C" CVector D_00897B40;
extern "C" CVector D_00897B20;
extern "C" UnkVirt_00446880* func_001ED790(s32, s32, s32);
extern "C" f32 func_00238390(void*);
extern "C" void func_004470B0(S446880*);
extern "C" void func_00447210(S446880*, s32);
extern "C" void func_00446D20(S446880*, u8);
extern "C" void func_002384E0(void* h, f32 t, CVector* a, CVector* b, CVector* c);
extern "C" void func_00238560(void* h, CVector* a, f32 t);
extern "C" CVector func_000ED2F0(const CVector& a, const CVector& b);
extern "C" CVector func_000ED300(const CVector& a, const CVector& b);
extern "C" CVector func_000DB420(void* a, const CVector& b);
extern "C" CVector func_001F9510(const CVector& a, const CVector& b, f32 t);
extern "C" CVector func_001F9310(const CVector& a, const CVector& b);
extern "C" CVector func_001F93C0(const CVector& a);
extern "C" f32 func_001F93B0(const CVector* v);
extern "C" void func_001F94D0(CVector*, f32);
extern "C" void func_00520D60(M44*, s32);
extern "C" void func_00518040(void*, const M44*, const void*);
extern "C" Q func_001F8BE0(const CVector& a, const CVector& b);
extern "C" void func_001F8830(Q* a, const Q* b);
extern "C" void func_00446880(S446880* s, s32 arg) {
    if (s->fF0 != 0) return;
    CVector a, b, c, d, e;
    u8 flag = 0;
    UnkVirt_00446880* p = func_001ED790(D_00872F48, 0, 0);
    if (p) {
        Message_MsgIsBoost o;
        p->query(&o);
        flag = o.r;
    }
    f32 t;
    f32 len = func_00238390(s->h);
    {
        CVector g;
        if (s->f80 == 6) {
            func_004470B0(s);
        } else if (s->f80 == 9) {
            if (arg) func_00447210(s, arg);
        } else {
            func_00446D20(s, flag);
            s->fAC = 0;
        }
        t = s->f74 + s->f28;
        if (s->fEC) {
            if (t >= len) t -= len;
            else if (t <= 0.0f) t += len;
        } else {
            if (t >= len) t = len;
            else if (t <= 0.0f) t = 0.0f;
        }
        func_002384E0(s->h, t, &s->v10, &d, &g);
        func_00238560(s->h, &a, 0.1f + t);
        func_000DB420(&b, func_000ED2F0(a, s->v10));
        func_000DB420(&b, func_001F9510(s->v30, b, 0.2f));
        func_000DB420(&s->v30, b);
        func_000DB420(&s->v50, func_001F9510(s->v50, d, 0.2f));
        func_000DB420(&c, func_001F9310(s->v30, s->v50));
        func_000DB420(&c, func_001F93C0(c));
        if (func_001F93B0(&c) < 0.1f) {
            c.y = 0.0f; c.z = 1.0f; c.x = 0.0f;
        }
        func_000DB420(&c, func_001F9510(s->v40, c, 0.2f));
        func_000DB420(&s->v40, c);
        func_001F94D0(&c, s->f20);
        func_000DB420(&s->v10, func_000ED300(s->v10, c));
        b.y = 0.0f;
    }
    Q q;
    M44 m;
    func_00520D60(&m, (s32)(182.04444f * s->f78));
    func_00518040(&b, &m, &b);
    s->q60 = func_001F8BE0(D_00897B40, s->v50);
    q = func_001F8BE0(D_00897B20, b);
    func_001F8830(&s->q60, &q);
}
