#include "common.h"
struct E_00348BB0 { s32 k; s32 k2; s32 p8; s32 pC; s32 p10; };
struct A_00348BB0 {
    E_00348BB0* d;
    E_00348BB0*& data() { return d; }
    E_00348BB0& operator[](u32 i) { return data()[i]; }
};
struct S_00348BB0 { char pad[0xAC]; u32 n; A_00348BB0 arr; u32 count() { return n; } };
extern "C" void func_00344200(S_00348BB0*, s32, f32);
extern "C" void func_00348BB0(S_00348BB0* s, s32 a, s32 b, f32 t) {
    for (u32 i = 0; i < s->count(); i++) {
        if (a == s->arr[i].k && b == s->arr[i].k2) func_00344200(s, s->arr[i].p8, t);
    }
}
