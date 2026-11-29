#include "common.h"
// Picks random animation ids from two local tables and sets up the controlled object (TENTATIVE roles).
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~C_0084A2C0() {}
};
class UnkVirt_001BBE20 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17();
    virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(int id);
    char pad[0x110];
    int h114;
};
extern f32 D_00872EF8;
extern "C" UnkVirt_001BBE20* func_00164070(void* self);
extern "C" u32 func_001E2BD0(void* o);
extern "C" void func_0016E2C0(void* o, int id);
extern "C" void func_001E2BC0(void* o);
extern "C" int func_00167510(int h, int* a, f32* b, int n);
extern "C" f32 func_00167660(int a);
extern "C" void func_001832D0(void* o, const C_0084A2C0& v);
extern "C" void func_00183660(void* o);
extern "C" void func_001856D0(void* o, int s);
extern "C" void func_00185D60(void* o, f32 v);
extern "C" C_0084A2C0 func_00188FA0(void* o);
extern "C" C_0084A2C0 func_000DB420(void* d, const C_0084A2C0* s);
extern "C" void func_001BBE20(char* self) {
    UnkVirt_001BBE20* o = func_00164070(self);
    int a;
    f32 b;
    int t1[6] = {0x96, 0x97, 0x98, 0x99, 0x9A, 0x9B};
    int t2[6] = {0x28, 0x29, 0x2A, 0x28, 0x29, 0x2A};
    func_0016E2C0(o, t1[func_001E2BD0(o) % 6]);
    func_001E2BC0(o);
    f32 v;
    if (func_00167510(o->h114, &a, &b, 0xD7)) v = b * func_00167660(a);
    else v = D_00872EF8;
    func_001832D0(o, C_0084A2C0(0.0f, v, 0.0f));
    func_00183660(o);
    func_001856D0(o, 0x1A);
    o->v36(t2[func_001E2BD0(o) % 6]);
    func_00185D60(o, -1.0f);
    func_001856D0(o, 0x23);
    func_000DB420(self + 0x60, &func_00188FA0(o));
}
