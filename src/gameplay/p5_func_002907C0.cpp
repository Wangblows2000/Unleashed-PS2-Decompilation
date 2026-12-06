#include "common.h"
struct S8 { s32 x, y; };
struct Z { s8 v; };
extern "C" {
extern void* D_00872F70;
void sq_pushobject(void* g, S8 b);
s32 sq_getinteger_Wrapper4(Z f, void* g, s32 n);
void func_00119B70(void* g);
}
class CD_SquirrelObject { public: s32 a; S8 b; s32 pad; CD_SquirrelObject(const CD_SquirrelObject&); ~CD_SquirrelObject(); };
extern "C" s32 func_002907C0(CD_SquirrelObject t) {
    sq_pushobject(D_00872F70, t.b);
    s32 v = sq_getinteger_Wrapper4(Z(), D_00872F70, -1);
    func_00119B70(D_00872F70);
    return v;
}
