#include "common.h"
struct S_0016B380 { char pad[4]; void* p4; char pad2[8]; int p10; int p14; };
class UnkVirt_0016B380 { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(); virtual void v36(); virtual void v37(void*, S_0016B380*); char pad2[0x118 - 0x20]; void* p118; char pad3[0x130 - 0x11C]; char p130[4]; };
extern "C" void* func_0016C030(void*);
extern "C" int func_0016EEE0(void*);
extern "C" int func_0016EF10(void*);
extern "C" void func_00388EE0(void*);
extern "C" int func_005169E0(void*, void*);
extern "C" void func_0052CA90(void*, int, int, int, u32);
extern "C" void func_005239A0(void*, int, int, int, u32);
extern "C" s32 D_00873190;
extern "C" void func_0016B380(UnkVirt_0016B380* self, void* a, S_0016B380* s, int b, u32 f, int c) {
    if (func_0016EEE0(func_0016C030(self)) != 0) return;
    if (func_0016EF10(func_0016C030(self)) == 0) return;
    if (self->p118) func_00388EE0(self->p118);
    if (c) self->v37(a, s);
    if (func_005169E0(s->p4, self->p130) != 1) {
        int y = s->p14;
        int x = s->p10;
        void* p = s->p4;
        if (f & ~2) func_0052CA90(p, x, y, b, f);
        else func_005239A0(p, x, y, b, f);
        D_00873190 = 0;
    }
}
