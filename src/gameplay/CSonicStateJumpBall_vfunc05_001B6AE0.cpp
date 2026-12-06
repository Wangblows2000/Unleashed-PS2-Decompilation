#include "common.h"
class UnkVirt_001B6AE0 { public:
  virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
  virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
  virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
  virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
  virtual s32 v20(void*);
};
extern "C" UnkVirt_001B6AE0* func_00164070(void*);
extern "C" s32 func_001E6A50(void*);
extern "C" s32 func_001DBE00(void*, void*);
extern "C" void func_00178130(void*);
extern "C" void CSonicStateJumpBall_vfunc05(void* self) {
    UnkVirt_001B6AE0* p = func_00164070(self);
    if (func_001E6A50(p)) {
        if (func_001DBE00(p, self)) return;
    } else {
        if (p->v20(self)) return;
    }
    func_00178130(self);
}
/* CSonicStateJumpBall_vfunc05 was func_001B6AE0 (address 0x001B6AE0); evidence: analysis/naming/names.csv */
