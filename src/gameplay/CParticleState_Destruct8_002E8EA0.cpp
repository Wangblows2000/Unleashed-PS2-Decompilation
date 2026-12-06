#include "common.h"
extern "C" void CVector_Destruct53(void* p, int f);
extern "C" void func_002E9EE0(void* p, int f);
extern "C" void TObject_Destruct(void* p, int f);
extern "C" void func_000D6BF0(void* p);
extern "C" u8 D_008537A0[];
extern "C" u8 D_00853060[];
class V { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); };
static inline void mm(void* m) { if (m) func_002E9EE0(m, 0); }
static inline void bb(char* t) {
    if (t) { *(void**)(t + 0x1C) = D_00853060; ((V*)t)->v12(); TObject_Destruct(t, 0); }
}
extern "C" void* CParticleState_Destruct8(char* t, short fl) {
    if (t) {
        *(void**)(t + 0x1C) = D_008537A0;
        CVector_Destruct53(t + 0x40, -1);
        char* m = t + 0x30;
        if (m) mm(m);
        bb(t);
        if (fl > 0) func_000D6BF0(t);
    }
    return t;
}
/* CParticleState_Destruct8 was func_002E8EA0 (address 0x002E8EA0); evidence: analysis/naming/names.csv */
