#include "common.h"
struct Ent { char* name; s32 a4; s32 a8; s32 aC; };
extern Ent D_0075AC10[];
extern Ent D_0075AC80[];
extern char D_007AD0A8[];
extern "C" void sq_pushstring(void*, char*, s32);
extern "C" void func_001173B0(void*, s32);
extern "C" void func_00117E60(void*, s32, s32);
extern "C" void sq_setparamscheck(void*, s32, s32);
extern "C" void sq_setnativeclosurename(void*, s32, char*);
extern "C" void sq_newslot(void*, s32, s32);
extern "C" s32 sqstd_register_stringlib(void* L) {
    s32 i;
    sq_pushstring(L, D_007AD0A8, -1);
    func_001173B0(L, 0);
    for (i = 0; D_0075AC10[i].name; i++) {
        sq_pushstring(L, D_0075AC10[i].name, -1);
        func_00117E60(L, D_0075AC10[i].a4, 0);
        sq_setparamscheck(L, D_0075AC10[i].a8, D_0075AC10[i].aC);
        sq_setnativeclosurename(L, -1, D_0075AC10[i].name);
        sq_newslot(L, -3, 0);
    }
    sq_newslot(L, -3, 0);
    for (i = 0; D_0075AC80[i].name; i++) {
        sq_pushstring(L, D_0075AC80[i].name, -1);
        func_00117E60(L, D_0075AC80[i].a4, 0);
        sq_setparamscheck(L, D_0075AC80[i].a8, D_0075AC80[i].aC);
        sq_setnativeclosurename(L, -1, D_0075AC80[i].name);
        sq_newslot(L, -3, 0);
    }
    return 1;
}
/* sqstd_register_stringlib was func_0015E030 (address 0x0015E030); evidence: analysis/naming/names.csv */
