#include "common.h"
struct T62Y { s32 a, b; };
class CD_SquirrelObject { public: CD_SquirrelObject() {} ~CD_SquirrelObject(); s32 h; T62Y y; };
struct T62Z { s8 v; };
extern "C" void* D_00872F70;
extern "C" s32 func_001F5230(void* a, void* b);
extern "C" CD_SquirrelObject func_001F5340(void* a, void* b);
extern "C" void sq_pushobject(void* d, T62Y y);
extern "C" s32 sq_getinteger_Wrapper4(T62Z c, void* d, s32 n);
extern "C" void func_00119B70(void* d);
extern "C" s32 ScriptTable_GetInt(void* self, void* a, void* b, s32 def) {
    if (func_001F5230(a, b)) {
        CD_SquirrelObject t = func_001F5340(a, b);
        sq_pushobject(D_00872F70, t.y);
        def = sq_getinteger_Wrapper4(T62Z(), D_00872F70, -1);
        func_00119B70(D_00872F70);
    }
    return def;
}
/* ScriptTable_GetInt was func_002A4650 (address 0x002A4650); evidence: analysis/naming/names.csv */
