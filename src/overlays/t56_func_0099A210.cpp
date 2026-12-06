#include "common.h"
struct C_0086F090;
extern "C" void func_001F94C0(C_0086F090*);
extern "C" void func_001F9760(C_0086F090*, const C_0086F090*);
struct C_0086F090 {
    f32 x, y, z;
    C_0086F090() { func_001F94C0(this); }
    C_0086F090(const C_0086F090& o) { func_001F9760(this, &o); }
    virtual ~C_0086F090() {}
};
struct C_0086EFB8 {
    u32 unk0; u32 unk4; u32 unk8;
    C_0086EFB8() { unk0 = 0; }
    virtual ~C_0086EFB8() {}
};
struct C_0086EF58 : C_0086EFB8 { C_0086F090* p; C_0086EF58(C_0086F090* v) : p(v) {} virtual ~C_0086EF58() {} };
struct C_0086F4D0 : C_0086EFB8 {
    const char* a; const char* b;
    C_0086F4D0(const char* x, const char* y) : a(x), b(y) {}
    virtual ~C_0086F4D0() {}
};
#define V8(n) virtual void v##n##a(); virtual void v##n##b(); virtual void v##n##c(); virtual void v##n##d(); \
    virtual void v##n##e(); virtual void v##n##f(); virtual void v##n##g(); virtual void v##n##h();
class UnkVirt_0099A210 {
public:
    char pad[0x1C];
    V8(0) V8(1) V8(2) V8(3) V8(4) V8(5) V8(6)
    virtual void v56(); virtual void v57(); virtual void v58(); virtual void v59();
    virtual void v60(); virtual void v61(); virtual void v62();
    virtual void v63(C_0086EFB8*);
};
struct O_0099A210 {
    char p0[0x520];
    char vec520[0xEA0 - 0x520];
    C_0086F090 vecEA0;
    char p1[0xEF8 - 0xEB0];
    u8 bEF8;
    u8 bEF9;
};
extern "C" void* D_00872F48;
extern "C" s32 D_00872B90;
extern "C" char D_0099FA00[];
extern "C" char D_0099FA10[];
extern "C" char D_0099FA18[];
extern "C" char D_0099FA20[];
extern "C" UnkVirt_0099A210* func_001ED790(void*, s32, s32);
extern "C" void* func_001ED970(void*);
extern "C" void* func_0016B850(void*);
extern "C" s32 func_009941A0(void*, s32);
extern "C" void func_003A2060(void*, C_0086EFB8*);
extern "C" C_0086F090 func_009866C0(C_0086F090*, void*);
extern "C" void Vec3_Normalize(C_0086F090*);
extern "C" f32 func_001F9300(C_0086F090*, C_0086F090*);
extern "C" void func_001F94D0(C_0086F090*, f32);
extern "C" void func_001F92F0(C_0086F090*, C_0086F090*);
extern "C" f32 func_001F93A0(C_0086F090*);
static inline bool check(C_0086F090& a, C_0086F090& b) {
    Vec3_Normalize(&a);
    f32 dot = func_001F9300(&a, &b);
    if (dot > 75.0f) return false;
    if (dot < 30.0f) return false;
    func_001F94D0(&a, dot);
    func_001F92F0(&b, &a);
    if (func_001F93A0(&b) > 7.5f) return false;
    return true;
}
extern "C" void func_0099A210(O_0099A210* o) {
    UnkVirt_0099A210* p = func_001ED790(D_00872F48, 0, 0);
    C_0086F090 v;
    C_0086EF58 q(&v);
    p->v63(&q);
    v.y += 0.6f;
    C_0086F090 d = func_009866C0(&v, o->vec520);
    bool ok = true;
    C_0086F090 a(o->vecEA0);
    C_0086F090 b(d);
    Vec3_Normalize(&a);
    f32 dot = func_001F9300(&a, &b);
    if (dot > 75.0f || dot < 30.0f) {
        ok = false;
    } else {
        func_001F94D0(&a, dot);
        func_001F92F0(&b, &a);
        if (func_001F93A0(&b) > 7.5f) ok = false;
    }
    void* s = func_0016B850(func_001ED790(D_00872F48, 0, 0));
    if (!o->bEF9) {
        if (ok) {
            if (!o->bEF8 && func_009941A0(s, D_00872B90)) {
                C_0086F4D0 m(D_0099FA00, D_0099FA10);
                func_003A2060(func_001ED970(D_00872F48), &m);
                o->bEF8 = ok;
            }
        } else if (o->bEF8) {
            C_0086F4D0 m(D_0099FA00, D_0099FA18);
            func_003A2060(func_001ED970(D_00872F48), &m);
            o->bEF8 = ok;
        }
    }
    if (!o->bEF9 && o->bEF8 && !func_009941A0(s, D_00872B90)) {
        C_0086F4D0 m(D_0099FA00, D_0099FA20);
        func_003A2060(func_001ED970(D_00872F48), &m);
        o->bEF9 = 1;
    }
}
