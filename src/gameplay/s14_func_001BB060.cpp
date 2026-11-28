#include "common.h"
class UnkVirt_001BB060 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42();
  virtual void v43(s32);
};
struct S14Self { char pad[0x70]; u8 f70; };
extern "C" UnkVirt_001BB060* func_00164070(S14Self*);
extern "C" void func_001E4CE0(void*);
extern "C" void func_0016E5B0(void*);
extern "C" void func_001856E0(void*, s32);
extern "C" void func_002D6320(void*, s32);
extern "C" void func_00176E00(void*);
extern "C" void func_001BB060(S14Self* self) {
    UnkVirt_001BB060* p = func_00164070(self);
    if (self->f70) func_001E4CE0(p);
    func_0016E5B0(p);
    func_001856E0(p, 0x53);
    p->v43(5);
    func_002D6320((char*)p + 0x3FC, 0xD);
    func_002D6320((void*)((int)p + 0x3FC), 0xE);
    func_00176E00(self);
}
