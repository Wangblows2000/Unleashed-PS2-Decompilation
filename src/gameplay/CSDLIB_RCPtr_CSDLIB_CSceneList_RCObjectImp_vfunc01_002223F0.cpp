#include "common.h"
extern "C" void func_00222560(void* p, void* q);
class UnkVirt_002223F0 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(void* p); };
extern "C" UnkVirt_002223F0* func_0028DEE0(void);
struct O { int a; void* b; };
static inline void d1(O* t) { if (t->b) func_00222560(t, t->b); }
static inline void d2(O* t) { if (t) { d1(t); } }
static inline void d3(O* t) { if (t) { d2(t); } }
static inline void d4(O* t) { if (t) { d3(t); func_0028DEE0()->v4(t); } }
extern "C" void CSDLIB_RCPtr_CSDLIB_CSceneList_RCObjectImp_vfunc01(void* u, O* p) {
    if (p) { d4(p); }
}
/* CSDLIB_RCPtr_CSDLIB_CSceneList_RCObjectImp_vfunc01 was func_002223F0 (address 0x002223F0); evidence: analysis/naming/names.csv */
