#include "common.h"
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0084A2C0() {}
};
typedef C_0084A2C0 V;
class UnkVirt_00206A10 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35(void*);
    char pad[0x110];
    void* f114;
};
typedef UnkVirt_00206A10 P;
extern "C" f32 fabsf(f32);
extern "C" s32 func_00167510(void*, s32*, f32*, s32);
extern "C" f32 func_00167660(s32);
extern f32 D_0087304C;
extern "C" char D_007C4040[];
extern "C" P* func_00164070();
extern "C" void func_0016E2C0(P*, s32);
extern "C" V func_00188FA0(P*);
extern "C" V func_000DB420(void*, const void*);
extern "C" void func_00189070(P*, const V&);
struct S20 { char pad[0x90]; u8 b90; char pad91[0xF]; V vA0; };
extern "C" V func_00206F40(S20*);
extern "C" void func_001832D0(P*, const V&);
extern "C" void func_001856E0(P*, s32);
extern "C" void func_001856D0(P*, s32);
extern "C" void func_00183660(P*);
extern "C" void func_00185AB0(P*, f32);
extern "C" void Vec3_Normalize(V*);
extern "C" void func_001859B0(P*, const V&);
extern "C" void func_000DCC90(void*, void*);
extern "C" void func_000D2760(void*, s32);
static inline f32 prm(P* t, s32 id) {
    s32 i;
    f32 f;
    f32 r;
    if (func_00167510(t->f114, &i, &f, id)) r = f * func_00167660(i);
    else r = D_0087304C;
    return r;
}
extern "C" void func_00206A10(S20* s) {
    struct { s32 a; s32 b; s32 c; } tmp;
    P* pl = func_00164070();
    func_0016E2C0(pl, 0x33);
    func_000DB420(&s->vA0, &func_00188FA0(pl));
    V up(0.0f, -prm(pl, 0x29), 0.0f);
    func_00189070(pl, up);
    V d = func_00206F40(s);
    func_001832D0(pl, d);
    func_001856E0(pl, 0x1A);
    func_001856D0(pl, 1);
    func_001856D0(pl, 2);
    func_001856D0(pl, 4);
    func_00183660(pl);
    func_00185AB0(pl, -1.0f);
    Vec3_Normalize(&d);
    if (fabsf(d.y) < 0.9f) func_001859B0(pl, d);
    s->b90 = 0;
    func_000DCC90(&tmp, D_007C4040);
    pl->v35(&tmp);
    func_000D2760(&tmp, -1);
}
