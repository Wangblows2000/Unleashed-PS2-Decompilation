#include "common.h"
struct Ent { const char* name; void* fn; s32 a; s32 b; };
extern "C" Ent D_0075AB70[];
extern "C" char D_007ACF20[];
extern "C" char D_007ACF30[];
extern "C" void func_00118F30(void* L);
extern "C" void func_00118F20(void* L);
extern "C" void sq_pushstring(void* L, const char* s, s32 n);
extern "C" s32 func_0011A500(void* L, s32 i);
extern "C" void func_001173B0(void* L, s32 n);
extern "C" void sq_settypetag(void* L, s32 a, s32 b);
extern "C" void func_00117E60(void* L, void* f, s32 n);
extern "C" void sq_setparamscheck(void* L, s32 a, s32 b);
extern "C" void sq_newslot(void* L, s32 i, s32 n);
extern "C" void func_00119B60(void* L, s32 n);
extern "C" void init_streamclass(void* L) {
    func_00118F30(L);
    sq_pushstring(L, D_007ACF20, -1);
    if (func_0011A500(L, -2) < 0) {
        sq_pushstring(L, D_007ACF20, -1);
        func_001173B0(L, 0);
        sq_settypetag(L, -1, 0x80000000);
        for (s32 i = 0; D_0075AB70[i].name; i++) {
            Ent* e = &D_0075AB70[i];
            sq_pushstring(L, e->name, -1);
            func_00117E60(L, e->fn, 0);
            sq_setparamscheck(L, e->a, e->b);
            sq_newslot(L, -3, 0);
        }
        sq_newslot(L, -3, 0);
        func_00118F20(L);
        sq_pushstring(L, D_007ACF30, -1);
        sq_pushstring(L, D_007ACF20, -1);
        func_0011A500(L, -4);
        sq_newslot(L, -3, 0);
        func_00119B60(L, 1);
    } else {
        func_00119B60(L, 1);
    }
    func_00119B60(L, 1);
}
/* init_streamclass was func_0015CF90 (address 0x0015CF90); evidence: analysis/naming/names.csv */
