#include "common.h"
struct CO_001F5B10_001F4700 { u32 a, b, c; CO_001F5B10_001F4700(); ~CO_001F5B10_001F4700(); };
typedef CO_001F5B10_001F4700 X223730;
struct T8_223730 { char b[8]; };
extern "C" char D_007C5CD8[];
extern "C" char D_007C5CD0[];
extern "C" void* func_00223870();
extern "C" void SqObject_RawSetIntUserPointer(X223730*, void*, void*);
extern "C" void SqObject_RawSetStringObject(void*, const char*, X223730*);
extern "C" X223730 func_001F5340(void*, const char*);
extern "C" s32 SqObject_GetSize(X223730*);
extern "C" X223730 SquirrelObject_GetValueInt(X223730*, s32);
extern "C" T8_223730* func_00223860(X223730*);
extern "C" void sq_pushobject(void*, T8_223730);
extern "C" void sq_gettypetag(void*, s32, void**);
extern "C" void func_00119B70(void*);
extern "C" void SqPlus_PopulateAncestry(void* L, void* tbl, void* ctx) {
    void* v;
    X223730 a;
    SqObject_RawSetIntUserPointer(&a, func_00223870(), ctx);
    SqObject_RawSetStringObject(tbl, D_007C5CD8, &a);
    X223730 list = func_001F5340(tbl, D_007C5CD0);
    s32 n = SqObject_GetSize(&list);
    if (n > 1) {
        for (s32 i = 0; i < n - 1; i++) {
            X223730 e = SquirrelObject_GetValueInt(&list, i);
            sq_pushobject(L, *func_00223860(&e));
            sq_gettypetag(L, -1, &v);
            SqObject_RawSetIntUserPointer(&a, v, ctx);
            func_00119B70(L);
        }
    }
}
/* SqPlus_PopulateAncestry was func_00223730 (address 0x00223730); evidence: analysis/naming/names.csv */
