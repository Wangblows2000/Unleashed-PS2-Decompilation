#include "common.h"
extern "C" s32 func_002864E0(void* p);
extern "C" void CsdmRCPtr_Assign(void* p, void* q);
extern "C" void func_0028CBF0(void* p);
struct S25O { char pad[0xC]; char sub[8]; s32 v; };
extern "C" void func_0028C8E0(S25O* o, void* q, s32 v) {
    if (func_002864E0(o->sub) && o->v == v) return;
    CsdmRCPtr_Assign(o->sub, q);
    o->v = v;
    func_0028CBF0(o);
}
