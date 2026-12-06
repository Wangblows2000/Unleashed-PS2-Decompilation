#include "common.h"
struct H { s32 a, b; };
struct SqObj { char b[12]; };
struct CC_00223900 { s32 a, b; CC_00223900(void* L); };
extern "C" H func_00223880(CC_00223900* h, s32 n);
extern "C" void SquirrelObject_ConstructFromHandle(SqObj* s, H h);
extern "C" void SqPlus_PopulateAncestry(void* L, SqObj* tbl, void* ctx);
extern "C" void sq_setinstanceup(void* L, s32 i, void* p);
extern "C" void sq_setreleasehook(void* L, s32 i, void* p);
extern "C" void SquirrelObject_Destruct(SqObj* s, s32 f);
extern "C" s32 func_00223680(void* L, void* up, void* hook) {
    CC_00223900 h(L);
    H r = func_00223880(&h, 1);
    SqObj so;
    SquirrelObject_ConstructFromHandle(&so, r);
    SqPlus_PopulateAncestry(L, &so, up);
    sq_setinstanceup(L, 1, up);
    sq_setreleasehook(L, 1, hook);
    SquirrelObject_Destruct(&so, -1);
    return 1;
}
