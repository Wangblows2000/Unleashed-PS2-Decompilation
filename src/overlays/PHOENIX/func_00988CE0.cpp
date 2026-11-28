#include "common.h"
extern "C" void func_001F94C0(void*);
struct V { f32 m[16]; };
struct C_0086BA78 { f32 x, y, z; C_0086BA78() { func_001F94C0(this); } C_0086BA78(int) {} virtual ~C_0086BA78() {} };
struct S { u8 p0[0x520]; f32 f520; f32 f524; u8 p1[0xA18 - 0x528]; void* arr[1]; u8 p2[0xA54 - 0xA1C]; f32 fA54; u8 p2b[0xA6C - 0xA58]; s32 wA6C; u8 p3[0xB14 - 0xA70]; f32 fB14; };
extern char D_007C2DD0[];
extern "C" s32 func_00322280(void*);
extern "C" void func_003225D0(void*, V*, f32);
extern "C" C_0086BA78 func_001F9D00(const V&);
extern "C" C_0086BA78 func_00984190(const C_0086BA78&, const void*);
extern "C" void func_00988CE0(S* s) {
    s->fB14 = 0.1f;
    C_0086BA78 o;
    void* p = s->arr[s->wA6C];
    if (func_00322280(p)) {
        V v;
        func_003225D0(p, &v, s->fA54);
        func_00984190(o, &func_001F9D00(v));
    } else {
        func_00984190(o, D_007C2DD0);
    }
    if (!(s->f524 < o.y)) s->f524 = o.y;
}
