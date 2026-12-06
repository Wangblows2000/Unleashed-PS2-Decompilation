#include "common.h"
struct Str { void* a; u32 b; void* c; };
struct O { char pad0[0xC]; void** fC; u32 f10; void* f14[5]; void* f28; s32 f2C; };
extern "C" {
void func_0048CF50(O*);
s32 func_001F5230(void*, char*);
void func_001F5340(Str*, void*, char*);
void SquirrelObject_Destruct(Str*, s32);
s32 SqObject_GetSize(Str*);
void** func_000D6BE0(u32);
void* func_000D6BD0(u32);
s32 func_002A46F0(O*, void*, char*, u32, char*, s32);
f32 func_002A37F0(O*, void*, char*, u32, char*, f32);
f32 ScriptTable_GetFloatAtKeyKey(O*, void*, char*, char*, f32);
void* CSonicBossBattery_Construct(void*, s32, s32, f32, f32);
void* CSonicBossLaser_Construct(void*, s32, f32, f32);
void func_0048EB00(O*, Str*, void**);
extern char D_007FEED8[], D_007FEEE8[], D_007FEEF0[], D_007FEEF8[], D_007FEF00[];
}
extern "C" void CSonicBossBatteryController_vfunc00(O* self, void* so) {
    char names[5][32] = {"WideRandom", "WideAll", "Roll", "SimpleAll", "Wall"};
    Str t2;
    func_0048CF50(self);
    if (!func_001F5230(so, D_007FEED8)) return;
    {
        Str t;
        func_001F5340(&t, so, D_007FEED8);
        self->f10 = SqObject_GetSize(&t);
        SquirrelObject_Destruct(&t, -1);
    }
    if (self->f10) {
        self->fC = func_000D6BE0(self->f10 << 2);
        for (u32 i = 0; i < self->f10; i++) {
            s32 type = func_002A46F0(self, so, D_007FEED8, i, D_007FEEE8, 0);
            f32 r = func_002A37F0(self, so, D_007FEED8, i, D_007FEEF0, 0.0f);
            f32 l = func_002A37F0(self, so, D_007FEED8, i, D_007FEEF8, 0.0f);
            void* p = func_000D6BD0(0x430);
            if (p) p = CSonicBossBattery_Construct(p, type, self->f2C, r, l);
            self->fC[i] = p;
        }
    }
    if (func_001F5230(so, D_007FEF00)) {
        f32 r = ScriptTable_GetFloatAtKeyKey(self, so, D_007FEF00, D_007FEEF0, 0.0f);
        f32 l = ScriptTable_GetFloatAtKeyKey(self, so, D_007FEF00, D_007FEEF8, 0.0f);
        void* p = func_000D6BD0(0x490);
        if (p) p = CSonicBossLaser_Construct(p, 1, r, l);
        self->f28 = p;
    }
    for (s32 i = 0; i < 5; i++) {
        char* n = names[i];
        if (func_001F5230(so, n)) {
            func_001F5340(&t2, so, n);
            func_0048EB00(self, &t2, &self->f14[i]);
            SquirrelObject_Destruct(&t2, -1);
        }
    }
}
/* CSonicBossBatteryController_vfunc00 was func_0048E860 (address 0x0048E860); evidence: analysis/naming/names.csv */
