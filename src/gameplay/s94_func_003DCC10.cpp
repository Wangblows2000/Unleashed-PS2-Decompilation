#include "common.h"
class UnkVirt_003DCC10 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(s32 a); };
extern "C" {
UnkVirt_003DCC10* func_00164070(void* p);
s32 func_001856C0(void* p, s32 a);
void func_0016E2C0(void* p, s32 a);
void func_001856D0(void* p, s32 a);
void func_00360DC0(void* p);
s32 func_00680488();
}
struct S94O { char pad[0x78]; u8 f78; };
extern "C" void func_003DCC10(S94O* self) {
    UnkVirt_003DCC10* o = func_00164070(self);
    if (func_001856C0(o, 0x20) == 0) {
        func_0016E2C0(o, 0x26);
        func_001856D0(o, 1);
        func_001856D0(o, 2);
        func_001856D0(o, 4);
        func_001856D0(o, 0x47);
        func_00360DC0(self);
        s32 n = 0x2B;
        self->f78 = 1;
        n += func_00680488() % 2;
        func_00164070(self)->v36(n);
    }
}
