#include "common.h"
struct CVector_MORAY {
    f32 x, y, z;
    CVector_MORAY(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_MORAY() {}
};
typedef CVector_MORAY V;
struct M { u8 b[64]; };
struct P { f32 a; s32 b; P() : a(0), b(0) {} };
struct G { u8 p0[0x70]; f32 f70; f32 f74; f32 f78; };
struct S {
    u8 p0[0x4D0]; M u4D0; u8 p510[0x594 - 0x510]; void* u594;
    u8 p598[0xA04 - 0x598]; s32 uA04; s32 uA08; u8 pA0C[0xA50 - 0xA0C]; u32 uA50; u8 pA54[0xA80 - 0xA54]; s32 uA80; u8 pA84[4];
    u8 uA88[0xC00 - 0xA88]; M uC00; M uC40; s32 uC80; u8 pC84[0xCFC - 0xC84]; s32 uCFC;
    u8 pD00[0xDC0 - 0xD00]; f32 fDC0; s32 wDC4[5]; u8 pDD8[0xDE8 - 0xDD8]; s32 uDE8;
};
extern "C" char D_007C2DE0[];
extern "C" s32 D_009A3790[];
extern "C" s32 D_009A3720[];
extern "C" char D_009A3A68[];
extern "C" void func_00985860(S*);
extern "C" void func_00161D50(void*, P*);
extern "C" void func_00279180(S*);
extern "C" void func_00417580(S*);
extern "C" s32 func_00681890(s32, const char*);
extern "C" s32 func_0039CCF0(void*, s32, M*, M*);
extern "C" void func_001FA490(M*, const void*);
extern "C" void func_00985B20(S*);
extern "C" void func_00985DD0(S*);
extern "C" void func_00984640(S*);
extern "C" void func_00984090(S*);
extern "C" void func_00986460(S*);
extern "C" void func_00986680(S*);
extern "C" void func_00984F70(S*);
extern "C" V func_001F9D00(const void*);
extern "C" void func_0098C470(S*);
extern "C" void func_0098C610(S*);
extern "C" s32 func_00680488();
extern "C" void func_001F9F50(M*, s32);
extern "C" void func_001FA0B0(M*, const V*);
extern "C" void func_003BFB60(s32, M*);
extern "C" void func_0098C700(S*);
extern "C" f32 func_001F7E20();
extern "C" G* func_002EFB60();
extern "C" void func_009849C0(S*);
extern "C" void func_0098C770(S*);
static inline void spin(S* s) {
    for (u32 i = 0; i < 5; i++) {
        M m;
        func_001FA490(&m, D_007C2DE0);
        func_001F9F50(&m, (s32)(182.04443f * (f32)(func_00680488() % 360)));
        func_001FA0B0(&m, &V(20.0f, 4.7f, 0.0f));
        func_001F9F50(&m, (s32)(182.04443f * (f32)(func_00680488() % 360)));
        func_003BFB60(s->wDC4[i], &m);
    }
}
extern "C" void func_0098EE70(S* s, f32 dt) {
    s->uA80 = (s32)((f32)s->uA80 + dt);
    P p;
    p.a = dt;
    p.b = s->uA80;
    func_00985860(s);
    switch (s->uC80) { case 1: if (s->uA08 == 1) s->uCFC = 1; break; }
    func_00161D50(s->uA88, &p);
    func_00279180(s);
    func_00417580(s);
    s32 k;
    if (s->u594 == 0 || func_00681890(k = D_009A3790[0], D_009A3A68) == 0 || func_0039CCF0(s->u594, k, &s->uC00, &s->u4D0) == 0) {
        func_001FA490(&s->uC00, &s->u4D0);
    }
    if (s->u594 == 0 || func_00681890(k = D_009A3720[0], D_009A3A68) == 0 || func_0039CCF0(s->u594, k, &s->uC40, &s->u4D0) == 0) {
        func_001FA490(&s->uC40, &s->u4D0);
    }
    func_00985B20(s);
    func_00985DD0(s);
    func_00984640(s);
    func_00984090(s);
    func_00986460(s);
    func_00986680(s);
    func_00984F70(s);
    func_001F9D00(&s->u4D0);
    func_0098C470(s);
    func_0098C610(s);
    if (s->uA50 == 3) return;
    spin(s);
    func_0098C700(s);
    if (s->uDE8 == 0) {
        if (s->uA04 != 6 && (u32)s->uA04 > 2) s->fDC0 += func_001F7E20();
        f32 lim = 0.0f;
        switch (s->uA50) {
        case 0: lim = 60.0f * func_002EFB60()->f70; break;
        case 1: lim = 60.0f * func_002EFB60()->f74; break;
        case 2: lim = 60.0f * func_002EFB60()->f78; break;
        }
        if (!(s->fDC0 < lim)) {
            if (s->uA08 == 0) {
                s->fDC0 = 0.0f;
                func_009849C0(s);
            } else {
                s->uCFC = 1;
            }
        }
    }
    func_0098C770(s);
}
