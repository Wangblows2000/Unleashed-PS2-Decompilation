#include "common.h"
extern "C" void* func_000D6BD0(unsigned int n);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
extern "C" void func_001F94C0(void* p);
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0() { func_001F94C0(this); } virtual ~C_0084A2C0() {} };
extern "C" s32 D_00815CA0[];
extern "C" char D_007C2DD0[];
extern "C" C_0084A2C0 func_000DB420(C_0084A2C0* v, char* s);
struct Hd {
    s32 x0;
    s32 x4;
    s32 x8;
    u8 bC;
    C_0084A2C0 v;
    Hd() { x0 = 0; x4 = 0; x8 = D_00815CA0[0]; bC = 1; func_000DB420(&v, D_007C2DD0); }
};
struct Val { s32 a, b; };
struct Arg { s32 a, b; Arg(const Val& x) { a = x.a; b = x.b; } };
struct CO_001F47C0_001F4700;
extern "C" void func_001F5B10(CO_001F47C0_001F4700* o);
struct CO_001F47C0_001F4700 {
    s32 a;
    Val v;
    CO_001F47C0_001F4700(Val x);
    CO_001F47C0_001F4700() { func_001F5B10(this); }
    ~CO_001F47C0_001F4700();
};
typedef CO_001F47C0_001F4700 Obj;
extern "C" s32 func_00119AD0(void* L);
extern "C" void func_0011AB60(Val* v);
extern "C" void func_0011A930(void* L, s32 n, Val* v);
extern "C" void SqObject_RawSetIntUserPointer(Obj* o, s32 f, void* h);
extern "C" void SqObject_RawSetStringObject(Obj* o, const char* s, Obj* t);
extern "C" Obj func_001F5340(Obj* o, const char* s);
extern "C" s32 SqObject_GetSize(Obj* o);
extern "C" Obj SquirrelObject_GetValueInt(Obj* o, s32 i);
extern "C" void sq_pushobject(void* L, Val v);
extern "C" void sq_gettypetag(void* L, s32 n, u32* r);
extern "C" void func_00119B70(void* L);
extern "C" void sq_setinstanceup(void* L, s32 n, void* h);
extern "C" void sq_setreleasehook(void* L, s32 n, void* f);
extern "C" char D_007FA3D0[];
extern "C" char D_007FA3C8[];
extern "C" void func_0043B7E0();
extern "C" void func_0043B790();
struct Args { s32 top; void* L; };
static inline Val getv(Args& a) {
    Val v;
    if (a.top > 0) {
        func_0011AB60(&v);
        func_0011A930(a.L, 1, &v);
    }
    return v;
}
static inline void reg(void* L, Obj& o, Hd* h, u32& r) {
        Obj t;
        SqObject_RawSetIntUserPointer(&t, (s32)func_0043B7E0, h);
        SqObject_RawSetStringObject(&o, D_007FA3D0, &t);
        Obj u = func_001F5340(&o, D_007FA3C8);
        s32 n = SqObject_GetSize(&u);
        if (n > 1) {
            n--;
            for (s32 i = 0; i < n; i++) {
                Obj e = SquirrelObject_GetValueInt(&u, i);
                sq_pushobject(L, e.v);
                sq_gettypetag(L, -1, &r);
                SqObject_RawSetIntUserPointer(&t, (s32)r, h);
                func_00119B70(L);
            }
        }
}
extern "C" s32 func_0043B4C0(void* L) {
    u32 r;
    Hd* h = new Hd();
    Args a;
    a.top = func_00119AD0(L);
    a.L = L;
    Val val = getv(a);
    Obj o(val);
    reg(L, o, h, r);
    sq_setinstanceup(L, 1, h);
    sq_setreleasehook(L, 1, (void*)func_0043B790);
    return 1;
}
