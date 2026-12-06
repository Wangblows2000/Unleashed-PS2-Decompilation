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
s32 func_001F5230(const P& a, const char* k);
P func_001F5340(const P& a, const char* k);
}
extern "C" f32 ScriptTable_GetFloat(void* self, const P& src, const char* k, f32 def) {
    if (func_001F5230(src, k)) {
        P t = func_001F5340(src, k);
        sq_pushobject(D_00872F70, t.b);
        f32 r = func_001F4520(Z(), D_00872F70, -1);
        func_00119B70(D_00872F70);
        return r;
    }
    return def;
}
/* ScriptTable_GetFloat was func_002A3640 (address 0x002A3640); evidence: analysis/naming/names.csv */
