#include "common.h"
struct S8 { s32 x, y; };
class CD_SquirrelObject { public: s32 a; S8 b; CD_SquirrelObject(const CD_SquirrelObject&); ~CD_SquirrelObject(); };
typedef CD_SquirrelObject P;
struct Z { s8 v; };
extern "C" {
extern void* D_00872F70;
void sq_pushobject(void* g, S8 b);
f32 func_001F4520(Z f, void* g, s32 n);
void func_00119B70(void* g);
}
extern "C" s32 func_001F5230(const P& a, const P& b);
extern "C" P func_001F5340(const P& a, const P& b);
extern "C" f32 ScriptTable_GetFloatAtKeyKey(void* self, const P& a, const P& b, const P& c, f32 def) {
    if (func_001F5230(a, b)) {
        s32 r;
        {
            P t = func_001F5340(a, b);
            r = func_001F5230(t, c);
        }
        if (r) {
            P t1 = func_001F5340(a, b);
            P t2 = func_001F5340(t1, c);
            sq_pushobject(D_00872F70, t2.b);
            f32 v = func_001F4520(Z(), D_00872F70, -1);
            func_00119B70(D_00872F70);
            return v;
        }
    }
    return def;
}
/* ScriptTable_GetFloatAtKeyKey was func_002A36E0 (address 0x002A36E0); evidence: analysis/naming/names.csv */
