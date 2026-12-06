#include "common.h"
extern "C" int func_00119AD0();
extern "C" void func_00118F20(void* s);
extern "C" void sq_pushstring(void* s, int a, int b);
extern "C" int sq_get(void* s, int a);
extern "C" void sq_settop(void* s, int a);
extern "C" int func_001173B0(void* s, int a);
extern "C" void func_001F48E0(void* s, int a);
extern "C" void sq_settypetag(void* s, int a, int b);
extern "C" void sq_newslot(void* s, int a, int b);
extern "C" void func_00119B60(void* s, int a);
extern "C" int SqPlus_CreateClass(void* s, void* x, int y, int z, int w) {
    int r = func_00119AD0();
    func_00118F20(s);
    sq_pushstring(s, z, -1);
    if (w) {
        sq_pushstring(s, w, -1);
        if (sq_get(s, -3) < 0) {
            sq_settop(s, r);
            return 0;
        }
    }
    if (func_001173B0(s, w != 0) < 0) {
        sq_settop(s, r);
        return 0;
    }
    func_001F48E0(x, -1);
    sq_settypetag(s, -1, y);
    sq_newslot(s, -3, 0);
    func_00119B60(s, 1);
    return 1;
}
/* SqPlus_CreateClass was func_001F4170 (address 0x001F4170); evidence: analysis/naming/names.csv */
