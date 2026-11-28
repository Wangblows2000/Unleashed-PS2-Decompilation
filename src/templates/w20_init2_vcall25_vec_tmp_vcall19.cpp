// Family template: func_@A0@(self); func_@A1@(self); self->v25(); a 16-byte stack temporary (vptr D_@A4@ stored at
// +0xC after use) is filled by func_@A2@(tmp, self + @N0@) and passed to func_@A3@(self, tmp); self->v19(@N1@, @N2@).
// Names UNKNOWN (TENTATIVE).
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" u8 D_@A4@[];
extern "C" void func_@A0@(void* o);
extern "C" void func_@A1@(void* o);
extern "C" void func_@A2@(void* d, void* s);
extern "C" void func_@A3@(void* o, void* t);
struct W20O_@SELF@ { u8 pad[0x1C]; };
struct W20V_@SELF@ : W20O_@SELF@ { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(int a, int b); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); };
extern "C" void func_@SELF@(W20V_@SELF@* self) {
    func_@A0@(self);
    func_@A1@(self);
    self->v25();
    u32 tmp[4];
    func_@A2@(tmp, (u8*)self + @N0@);
    func_@A3@(self, tmp);
    tmp[3] = (u32)D_@A4@;
    self->v19(@N1@, @N2@);
}
