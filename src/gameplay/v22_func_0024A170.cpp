#include "common.h"
extern "C" char D_007C2DD0[];
extern "C" char D_00880F30[];
struct E { f32 time; s32 type; s32 a; s32 b; };
struct S {
    char p0[0x80]; char m80[0x40]; char p1[0x3B4 - 0xC0];
    s32 w3B4; char p2[0x3CC - 0x3B8]; s32 w3CC; char p3[0x400 - 0x3D0];
    f32 f400; char p4[4]; s32 w408; char p5[2]; u16 h40E; s32 w410; char p6[0x428 - 0x414];
    E* p428; char p7[4]; s32 w430; s16 h434; s16 h436; u16 h438; char p8[0x860 - 0x43A];
    char m860[0x938 - 0x860]; char m938[0x2640 - 0x938]; char m2640[4];
};
class CC_001FA490 { public: char d[0x40]; CC_001FA490(const CC_001FA490& o); };
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
extern "C" int func_0024C300(S* s);
extern "C" int func_00250570(S* s, s32 a, f32 f);
extern "C" int func_0024BF30(S* s, s32 a, int b);
extern "C" void func_0025FEC0(void* p, s32 a);
extern "C" void func_0025FE00(void* p, f32 f);
extern "C" void func_0024C2C0(S* s, f32 f);
extern "C" void func_001F9D70(CC_001FA490* m, void* p);
extern "C" void func_001F9F50(CC_001FA490* m, int a);
extern "C" C_0084A2C0 func_001DA790(CC_001FA490* m, void* p);
extern "C" void func_002519D0(S* s, int a, C_0084A2C0* v);
extern "C" void func_001EF3E0(S* s);
extern "C" s32 func_00260130(void* p);
extern "C" f32 func_002600C0(void* p);
extern "C" void func_0029BE40(void* p, s32 a, f32 f);
extern "C" void func_0029BC70(void* p, s32 a);
extern "C" void func_002536A0(void* p);
extern "C" void func_0024A500(S* s, s32 a, s32 b);
extern "C" void func_0024A6E0(S* s, s32 a, s32 b);
extern "C" void func_0024A700(S* s, s32 a, s32 b);
extern "C" void func_0024A730(S* s, s32 a, s32 b);
extern "C" void func_0024A870(S* s, s32 a, s32 b);
extern "C" void func_0024AE00(S* s, s32 a, s32 b);
extern "C" void func_0024AF80(S* s, s32 a, s32 b);
extern "C" void func_0024AFB0(S* s, s32 a, s32 b);
extern "C" void func_0024B160(S* s, s32 a, s32 b);
extern "C" void func_0024B2D0(S* s, s32 a, s32 b);
static inline bool isEnd(E* e) { if (e->time < 0.0f) return true; return false; }
extern "C" void func_0024A170(S* s) {
    if (!s->w430) return;
    if (func_0024C300(s)) {
        s32 a = s->w410;
        s->w410 = 0;
        if (a == 0 || !func_00250570(s, a, 0.0f)) {
            s32 b = s->w3B4;
            if (b >= 0) {
                s32 c = s->h434;
                if (func_0024BF30(s, b, 0)) {
                    func_0025FEC0(s->m860, c);
                    func_0025FE00(s->m860, s->f400);
                    s->f400 = 1.0f;
                }
                s->w3B4 = -1;
            } else {
                s32 bb = (s->h438 & 1) != 0;
                if (!bb && s->h436 >= 0) {
                    func_0025FEC0(s->m860, s->h434);
                    s32 fl = (s->h438 & 0x20) != 0;
                    func_0024BF30(s, s->h436, 0);
                    if (fl == 1) func_0024C2C0(s, 0.05f);
                    func_0025FE00(s->m860, s->f400);
                    s->f400 = 1.0f;
                }
            }
        }
        u16 h = s->h40E;
        if (h != 0xFFFF && (h & 0x14)) {
            CC_001FA490 m(*(CC_001FA490*)s->m80);
            func_001F9D70(&m, D_007C2DD0);
            int ang = (s->h40E & 4) ? 0x4000 : 0xC000;
            func_001F9F50(&m, ang);
            C_0084A2C0 v = func_001DA790(&m, D_00880F30);
            func_002519D0(s, s->w3CC + ang, &v);
            func_001EF3E0(s);
            s->h40E &= 0xFFEB;
        }
    }
    s32 r = func_00260130(s->m860);
    func_0029BE40(s->m938, r, 60.0f * func_002600C0(s->m860));
    if (s->w408) func_0029BC70(s->m938, s->w408);
    if (s->p428) {
        f32 t = func_002600C0(s->m860);
        for (;;) {
            E* e = s->p428;
            if (!(e->time <= t)) return;
            switch (e->type) {
            case 0: func_0024A500(s, e->a, e->b); break;
            case 1: func_0024A6E0(s, e->a, e->b); break;
            case 2: func_0024A700(s, e->a, e->b); break;
            case 3: func_0024A730(s, e->a, e->b); break;
            case 4: func_0024A870(s, e->a, e->b); break;
            case 5: func_0024AE00(s, e->a, e->b); break;
            case 6: func_0024AF80(s, e->a, e->b); break;
            case 7: func_0024AFB0(s, e->a, e->b); break;
            case 8: func_0024B160(s, e->a, e->b); break;
            case 9: func_0024B2D0(s, e->a, e->b); break;
            }
            bool cont = !isEnd(++s->p428);
            if (!cont) break;
        }
        s->p428 = 0;
    } else {
        func_002536A0(s->m2640);
    }
}
