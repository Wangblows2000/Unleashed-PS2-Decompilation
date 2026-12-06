#include "common.h"
struct P5Y { s32 a, b; };
class CD_SquirrelObject { public: CD_SquirrelObject() {} ~CD_SquirrelObject(); s32 h; P5Y y; };
struct P5Z { s8 v; };
extern "C" {
extern void* D_00872F70;
s32 func_001F5230(void* src, const char* key);
CD_SquirrelObject func_001F5340(void* src, const char* key);
void sq_pushobject(void* d, P5Y y);
u8 func_001F4400(P5Z c, void* d, s32 n);
void func_00119B70(void* d);
}
extern "C" u8 ScriptTable_GetBoolOrDefault(void* self, void* src, const char* key, u8 def) {
    if (func_001F5230(src, key)) {
        CD_SquirrelObject t = func_001F5340(src, key);
        sq_pushobject(D_00872F70, t.y);
        s32 v = func_001F4400(P5Z(), D_00872F70, -1);
        func_00119B70(D_00872F70);
        return v;
    }
    return def;
}
/* ScriptTable_GetBoolOrDefault was func_002A4170 (address 0x002A4170); evidence: analysis/naming/names.csv */
