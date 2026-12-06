#include "common.h"
struct V { u32 a; int* p; };
struct Ob { u32 h; V v; };
struct Z { s8 v; };
extern "C" {
s32 func_001F5230(void* a, void* b);
void func_001F5340(void* r, void* a, void* b);
s32 SqObject_GetSize(void* o);
void SquirrelObject_Destruct(void* o, s32 f);
void SquirrelObject_GetValueInt(void* r, void* a, s32 n);
void sq_pushobject(void* d, V v);
s32 func_001F4400(Z z, void* d, s32 n);
void func_00119B70(void* d);
extern void* D_00872F70;
u8 ScriptTable_GetBoolAtIdxKey(void* self, void* a, void* b, s32 n, void* k, u8 def) {
    Ob o1;
    Ob o2;
    Ob o3;
    Ob o4;
    Ob o5;
    Ob o6;
    if (func_001F5230(a, b)) {
        func_001F5340(&o1, a, b);
        s32 ok = n < SqObject_GetSize(&o1);
        SquirrelObject_Destruct(&o1, -1);
        if (ok) {
            func_001F5340(&o2, a, b);
            SquirrelObject_GetValueInt(&o3, &o2, n);
            s32 ok2 = func_001F5230(&o3, k);
            SquirrelObject_Destruct(&o3, -1);
            SquirrelObject_Destruct(&o2, -1);
            if (ok2) {
                func_001F5340(&o4, a, b);
                SquirrelObject_GetValueInt(&o5, &o4, n);
                func_001F5340(&o6, &o5, k);
                sq_pushobject(D_00872F70, o6.v);
                s32 r = (u8)func_001F4400(Z(), D_00872F70, -1);
                func_00119B70(D_00872F70);
                SquirrelObject_Destruct(&o6, -1);
                SquirrelObject_Destruct(&o5, -1);
                SquirrelObject_Destruct(&o4, -1);
                return r;
            }
        }
    }
    return def;
}
}
/* ScriptTable_GetBoolAtIdxKey was func_002A4210 (address 0x002A4210); evidence: analysis/naming/names.csv */
