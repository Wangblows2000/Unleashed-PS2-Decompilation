#include "common.h"
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0084A2C0() {}
};
typedef C_0084A2C0 C;
struct Loc { char d[0x10]; };
class X {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(Loc* l);
};
struct S {
    char p0[0x70];
    s32 f70;
    s32 f74;
    f32 f78, f7C, f80, f84, f88, f8C, f90, f94;
    char p98[8];
    char vA0[0x10];
};
extern "C" {
X* func_00164070(S* s);
f32 func_00164080(S* s);
void func_001B9B40(S* s);
f32 func_001EC500(f32 f);
C func_0016F6D0(const void* v, f32 f);
void func_001832D0(X* x, const C& c);
void func_001871F0(X* x);
void func_00183560(X* x, const C& c);
C func_000ED300(const C& a, const C& b);
void func_001B9BB0(S* s, void* a, const C& c, f32 f);
void func_0016DEA0(X* x, const C& c);
C func_001F93C0(const void* v);
void func_000DCC90(Loc* p, const char* s);
void func_000D2760(Loc* p, s32 f);
extern void* D_00870F74;
extern void* D_00870F78;
extern void* D_00870F7C;
extern char D_007B7988[];
void func_001B97F0(S* s) {
    X* x = func_00164070(s);
    s->f80 = s->f7C;
    s->f7C = func_00164080(s);
    s->f78 = s->f78 + (s->f7C - s->f80);
    func_001B9B40(s);
    switch (s->f70) {
    case 0:
        if (!(func_001EC500(s->f78) < 4.0f)) {
            func_001832D0(x, func_0016F6D0(s->vA0, 1.5f));
            s->f70 = 1;
        }
        break;
    case 1:
        if (!(func_001EC500(s->f78) < 17.0f)) {
            func_001871F0(x);
            func_00183560(x, C(0.0f, 2.0f, 0.0f));
            s->f70 = 2;
        }
        break;
    case 2:
        if (!(func_001EC500(s->f78) < 22.0f)) {
            switch (s->f74) {
            case 0: {
                func_001B9BB0(s, D_00870F74, func_000ED300(C(0.0f, s->f84, 0.0f), func_0016F6D0(s->vA0, s->f88)), s->f8C);
                Loc l;
                func_000DCC90(&l, D_007B7988);
                x->v35(&l);
                func_000D2760(&l, -1);
                break;
            }
            case 1: {
                func_0016DEA0(x, C(0.0f, 0.4f, 0.0f));
                func_001B9BB0(s, D_00870F78, func_0016F6D0(s->vA0, s->f90), s->f94);
                Loc l;
                func_000DCC90(&l, D_007B7988);
                x->v35(&l);
                func_000D2760(&l, -1);
                break;
            }
            case 2:
                func_001B9BB0(s, D_00870F7C, func_001F93C0(s->vA0), -1.0f);
                break;
            }
        }
        break;
    }
}
}
