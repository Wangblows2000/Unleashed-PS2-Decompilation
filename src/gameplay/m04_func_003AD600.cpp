#include "common.h"
struct CO_000E1670_000E16E0 { char pad[0x10];
    CO_000E1670_000E16E0(); ~CO_000E1670_000E16E0(); };
struct Res3AD600 { char pad[8]; u32 flags; };
struct Obj3AD600 { char pad[0x5E4]; char m5E4[0x44]; char m628[0x40C]; u8 fA34; };
extern "C" CO_000E1670_000E16E0* D_00872CC0;
extern "C" u8 D_0087346C;
extern "C" void* D_0087307C;
extern "C" char D_007F0A58[];
extern "C" char D_007F0A68[];
extern "C" char D_007F0A88[];
extern "C" char D_007F0A90[];
extern "C" char D_007EFEE8[];
extern "C" Res3AD600* func_000E19A0(CO_000E1670_000E16E0* m);
extern "C" void func_003AD2F0(Obj3AD600* o);
extern "C" s32 func_00217440(void* a, const char* name, const char* anim);
extern "C" void func_002167F0(void* a, f32 t);
inline CO_000E1670_000E16E0* inst3AD600() {
    if (!D_00872CC0) {
        static CO_000E1670_000E16E0 obj;
        D_00872CC0 = &obj;
    }
    return D_00872CC0;
}
extern "C" void func_003AD600(Obj3AD600* o) {
    if (o->fA34 & 1) return;
    const char* names[4] = { D_007F0A58, D_007F0A68, D_007F0A88, 0 };
    u32 f = func_000E19A0(inst3AD600())->flags;
    if ((f & 1) || (f & 4)) {
        func_003AD2F0(o);
        return;
    }
    for (s32 i = 0; names[i]; i++) {
        if (!func_00217440(o->m628, names[i], D_007EFEE8)) {
            if (D_0087346C) func_002167F0(D_0087307C, 24.5f);
            return;
        }
    }
    if (func_00217440(o->m5E4, D_007F0A90, D_007EFEE8)) func_003AD2F0(o);
}
