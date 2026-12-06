#include "common.h"
extern "C" void GimTrigger_Construct(void* t, void* a);
extern "C" u8 D_00858590[], D_008585C0[];
class UnkVirt_0041AC70 { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); };
extern "C" void* GimTriggerSolid_Construct(char* t, s32* a) {
    GimTrigger_Construct(t, a);
    *(void**)(t + 0x1C) = D_00858590;
    *(void**)(t + 0x48) = D_008585C0;
    s32* d = (s32*)(t + 0x170);
    s32* s = a;
    int n = 0x13;
    do { *d++ = *s++; n--; } while (n > 0);
    t[0x1BC] = 0;
    t[0x1BD] = 0;
    ((UnkVirt_0041AC70*)t)->v25();
    return t;
}
/* GimTriggerSolid_Construct was func_0041AC70 (address 0x0041AC70); evidence: analysis/naming/names.csv */
