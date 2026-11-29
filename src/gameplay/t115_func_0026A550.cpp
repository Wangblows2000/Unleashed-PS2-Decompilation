#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); }
    virtual ~C_0084A2C0() {}
};
struct St { char pad0[8]; s32 m8; char padC[0x60 - 0xC]; f32 m60; char pad64[4]; f32 m68; char pad6C[0x140 - 0x6C]; C_0084A2C0 m140; char pad150[0x10]; C_0084A2C0 m160; };
struct Ob {
    char pad0[0x37C]; u8 m37C; char pad37D[2]; u8 m37F;
    char pad380[0x438 - 0x380]; u16 m438; u16 m43A;
    char pad43C[0x12DC - 0x43C]; f32 m12DC; f32 m12E0;
    char pad12E4[0x1630 - 0x12E4]; C_0084A2C0 m1630;
};
extern "C" void func_0024BF30(Ob* o, int a, int b);
extern "C" C_0084A2C0* func_001EF220(Ob* o);
extern "C" C_0084A2C0 func_000ED2F0(const C_0084A2C0& a, const C_0084A2C0& b);
extern "C" C_0084A2C0 func_0016F6F0(const C_0084A2C0& a, f32 f);
extern "C" C_0084A2C0 func_000DB420(C_0084A2C0* d, const C_0084A2C0& s);
extern "C" f32 func_002600C0(void* p);
extern "C" s32 func_0024C300(Ob* o);
extern "C" void func_002676B0(St* s, int n, Ob* o);
extern "C" void func_00248520(Ob* o, C_0084A2C0* v, f32 f);
extern "C" void func_0026A550(St* st, Ob* obj) {
    if (st->m8 == 0) {
        func_0024BF30(obj, 0x1E, 0);
        obj->m37F = 1;
        obj->m37C = 0;
        st->m68 = 2.0f;
        C_0084A2C0 v(*func_001EF220(obj));
        func_000DB420(&st->m140, func_0016F6F0(func_000ED2F0(st->m160, v), 0.016666668f));
        st->m8++;
    } else if (st->m8 == 1) {
        if (func_002600C0((char*)obj + 0x860) < 0.13f) return;
        st->m8++;
        st->m60 = obj->m12E0;
        C_0084A2C0 v(obj->m1630);
        f32 sc = obj->m12E0;
        f32 a = v.x * sc;
        f32 c = v.z * sc;
        f32 b = obj->m12DC;
        st->m140.x = a;
        st->m140.y = b;
        st->m140.z = c;
        obj->m438 &= 0xFFF9;
    } else if (st->m8 == 2) {
        C_0084A2C0 v(obj->m1630);
        st->m140.x = v.x * obj->m12E0;
        st->m140.z = v.z * obj->m12E0;
        if (func_0024C300(obj)) {
            obj->m37F = 0;
            obj->m37C = 0;
            st->m8++;
            func_002676B0(st, 3, obj);
            obj->m43A |= 2;
            C_0084A2C0 w(obj->m1630);
            func_00248520(obj, &w, 1.0f);
            return;
        }
    }
}
