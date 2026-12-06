#include "common.h"
extern "C" char D_007FE088[];
extern "C" char D_007FE098[];
extern "C" void func_00218440(void* p, f32 f);
extern "C" s32 func_002173B0(void* p, char* s);
extern "C" void func_00217220(void* p);
struct T { char pad[0x190]; f32 f; char pad2[0x5EC - 0x194]; char sub[0x18]; u8 flag; };
extern "C" void Hud_UpdateDamageEffectScenes(T* t) {
    func_00218440(t->sub, t->f);
    if (t->flag && func_002173B0(t->sub, D_007FE088) && func_002173B0(t->sub, D_007FE098)) {
        func_00217220(t->sub);
        t->flag = 0;
    }
}
/* Hud_UpdateDamageEffectScenes was func_0047B830 (address 0x0047B830); evidence: analysis/naming/names.csv */
