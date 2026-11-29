#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
class UnkVirt_00695040 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35();
    virtual void v36(int);
};
struct G3 { f32 x, y, z; };
struct S69 { char pad[0x90]; char m90[0x1C]; f32 fAC; char padB0[0xE1 - 0xB0]; u8 bE1; char padE2[2]; int fE4; };
extern "C" G3 D_008B40C0;
extern "C" UnkVirt_00695040* func_00164070(S69*);
extern "C" void func_00185AB0(UnkVirt_00695040*, f32);
extern "C" void func_001856E0(UnkVirt_00695040*, int);
extern "C" void func_00183660(UnkVirt_00695040*);
extern "C" C_0084A2C0 func_00188FA0(UnkVirt_00695040*);
extern "C" C_0084A2C0 func_000DB420(void*, const C_0084A2C0&);
extern "C" void func_00189070(UnkVirt_00695040*, const C_0084A2C0&);
extern "C" void func_00188860(UnkVirt_00695040*, G3*);
extern "C" void func_0016E2C0(UnkVirt_00695040*, int);
extern "C" void func_006955F0(S69*);
extern "C" void func_00695820(S69*);
extern "C" void func_00695910(S69*);
extern "C" void func_00695040(S69* s) {
    UnkVirt_00695040* o = func_00164070(s);
    func_00185AB0(o, -1.0f);
    func_001856E0(o, 0x1A);
    func_001856E0(o, 4);
    func_00183660(o);
    func_000DB420(s->m90, func_00188FA0(o));
    {
        C_0084A2C0 z(0.0f, 0.0f, 0.0f);
        func_00189070(o, z);
    }
    f32 k = 0.0f;
    if (D_008B40C0.x != k || D_008B40C0.y != k || D_008B40C0.z != k) func_00188860(o, &D_008B40C0);
    func_0016E2C0(o, 2);
    if (s->bE1) {
        func_006955F0(s);
        return;
    }
    func_00695820(s);
    s->fE4 = -1;
    s->fAC = 3.5f;
    func_00695910(s);
    o->v36(3);
}
