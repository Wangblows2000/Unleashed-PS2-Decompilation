#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
class UnkVirt_0020B500 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); };
extern "C" UnkVirt_0020B500* func_00164070();
extern "C" void func_00185AB0(void*, f32);
extern "C" C_0084A2C0 func_00183250(void*);
extern "C" void func_001832D0(void*, void*);
extern "C" void func_0016E2C0(void*, s32);
extern "C" void func_001856D0(void*, s32);
extern "C" void func_0020B500() {
    UnkVirt_0020B500* s = func_00164070();
    func_00185AB0(s, -1.0f);
    {
        C_0084A2C0 v = func_00183250(s);
        C_0084A2C0 w(0.0f, v.y, 0.0f);
        func_001832D0(s, &w);
    }
    func_0016E2C0(s, 5);
    func_001856D0(s, 0x13);
    s->v25();
}
