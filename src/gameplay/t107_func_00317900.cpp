#include "common.h"
extern "C" void* func_000D6BD0(unsigned int n);
void* operator new(unsigned int n) { return func_000D6BD0(n); }
struct Val { s32 a, b; };
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0();
    virtual ~C_0084A2C0() {}
};
extern "C" void func_001F94C0(C_0084A2C0* v);
inline C_0084A2C0::C_0084A2C0() { func_001F94C0(this); }
extern "C" u8 D_00853F48[];
extern "C" u8 D_0084A2C0[];
struct Holder { void* vt; C_0084A2C0* p; };
struct Arg { s32 a, b; Arg(const Val& x) { b = x.b; a = x.a; } };
struct CO_001F47C0_001F4700;
extern "C" void func_001F5B10(CO_001F47C0_001F4700* o);
struct CO_001F47C0_001F4700 {
    s32 a;
    Val v;
    CO_001F47C0_001F4700(Arg x);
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
extern "C" void sq_gettypetag(void* L, s32 n, s32* r);
extern "C" void func_00119B70(void* L);
extern "C" void sq_setinstanceup(void* L, s32 n, void* h);
extern "C" void sq_setreleasehook(void* L, s32 n, void* f);
extern "C" char D_007D3550[];
extern "C" char D_007D3548[];
extern "C" void func_0021FF90();
extern "C" void func_00317AE0();
static inline Val getv(void* L) {
    Val v;
    if (func_00119AD0(L) > 0) {
        func_0011AB60(&v);
        func_0011A930(L, 1, &v);
    }
    return v;
}
static inline void reg(void* L, Obj& o, Holder* h, s32& r) {
        Obj t;
        SqObject_RawSetIntUserPointer(&t, (s32)func_0021FF90, h);
        SqObject_RawSetStringObject(&o, D_007D3550, &t);
        Obj u = func_001F5340(&o, D_007D3548);
        s32 n = SqObject_GetSize(&u);
        if (n > 1) {
            for (s32 i = 0; i < n - 1; i++) {
                Obj e = SquirrelObject_GetValueInt(&u, i);
                sq_pushobject(L, e.v);
                sq_gettypetag(L, -1, &r);
                SqObject_RawSetIntUserPointer(&t, r, h);
                func_00119B70(L);
            }
        }
}
extern "C" s32 func_00317900(void* L) {
    s32 r;
    Holder* h;
    if ((h = (Holder*)func_000D6BD0(8)) != 0) {
        h->vt = D_00853F48;
        C_0084A2C0* q;
        if ((q = (C_0084A2C0*)func_000D6BD0(0x10)) != 0) {
            *(void**)((char*)q + 0xC) = D_0084A2C0;
            func_001F94C0(q);
        }
        h->p = q;
    }
    Obj o(getv(L));
    reg(L, o, h, r);
    sq_setinstanceup(L, 1, h);
    sq_setreleasehook(L, 1, (void*)func_00317AE0);
    return 1;
}
