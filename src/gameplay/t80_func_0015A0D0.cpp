#include "common.h"
struct Reg15A0D0 { const char* name; void* f; s32 nparamscheck; const char* typemask; };
extern "C" Reg15A0D0 D_0075AA40[];
extern "C" char D_007ACCB8[];
extern "C" char D_007ACCC8[];
extern "C" void sq_pushstring(void* v, const char* s, s32 len);
extern "C" void func_00117E60(void* v, void* f, s32 nfree);
extern "C" void sq_setparamscheck(void* v, s32 n, const char* mask);
extern "C" void sq_setnativeclosurename(void* v, s32 idx, const char* name);
extern "C" void sq_newslot(void* v, s32 idx, s32 bstatic);
extern "C" void func_00116CB0(void* v, s32 n);
extern "C" void func_00116D90(void* v, f32 f);
extern "C" s32 sqstd_register_mathlib(void* v) {
    s32 i = 0;
    while (D_0075AA40[i].name != 0) {
        sq_pushstring(v, D_0075AA40[i].name, -1);
        func_00117E60(v, D_0075AA40[i].f, 0);
        sq_setparamscheck(v, D_0075AA40[i].nparamscheck, D_0075AA40[i].typemask);
        sq_setnativeclosurename(v, -1, D_0075AA40[i].name);
        sq_newslot(v, -3, 0);
        i++;
    }
    sq_pushstring(v, D_007ACCB8, -1);
    func_00116CB0(v, 0x7FFFFFFF);
    sq_newslot(v, -3, 0);
    sq_pushstring(v, D_007ACCC8, -1);
    func_00116D90(v, 3.1415927f);
    sq_newslot(v, -3, 0);
    return 0;
}
/* sqstd_register_mathlib was func_0015A0D0 (address 0x0015A0D0); evidence: analysis/naming/names.csv */
