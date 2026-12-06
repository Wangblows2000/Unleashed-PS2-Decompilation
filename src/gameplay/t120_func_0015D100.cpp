#include "common.h"
struct LEnt { const char* name; void* fn; s32 a; s32 b; };
extern "C" char D_007ACF38[];
extern "C" char D_007ACF20[];
extern "C" {
s32 func_00119080(void* L, s32 i);
s32 sq_throwerror(void* L, const char* s);
s32 func_00119AD0(void* L);
void init_streamclass(void* L);
void func_00118F30(void* L);
void sq_pushstring(void* L, const char* s, s32 n);
s32 func_0011A500(void* L, s32 i);
void func_001173B0(void* L, s32 n);
void sq_settypetag(void* L, s32 i, void* p);
void func_00117E60(void* L, void* f, s32 n);
void sq_setparamscheck(void* L, s32 a, s32 b);
void sq_setnativeclosurename(void* L, s32 i, const char* s);
void sq_newslot(void* L, s32 i, s32 n);
void func_00119B60(void* L, s32 n);
void func_00119B80(void* L, s32 i);
void sq_settop(void* L, s32 top);
}
extern "C" s32 declare_stream(void* L, const char* name, void* p, const char* base, LEnt* ta, LEnt* tb) {
    if (func_00119080(L, -1) != 0x0A000020) {
        return sq_throwerror(L, D_007ACF38);
    }
    s32 top = func_00119AD0(L);
    init_streamclass(L);
    func_00118F30(L);
    sq_pushstring(L, base, -1);
    sq_pushstring(L, D_007ACF20, -1);
    if (func_0011A500(L, -3) >= 0) {
    func_001173B0(L, 1);
    sq_settypetag(L, -1, p);
    s32 i;
    for (i = 0; ta[i].name != 0; i++) {
        sq_pushstring(L, ta[i].name, -1);
        func_00117E60(L, ta[i].fn, 0);
        sq_setparamscheck(L, ta[i].a, ta[i].b);
        sq_setnativeclosurename(L, -1, ta[i].name);
        sq_newslot(L, -3, 0);
    }
    sq_newslot(L, -3, 0);
    func_00119B60(L, 1);
    for (i = 0; tb[i].name != 0; i++) {
        sq_pushstring(L, tb[i].name, -1);
        func_00117E60(L, tb[i].fn, 0);
        sq_setparamscheck(L, tb[i].a, tb[i].b);
        sq_setnativeclosurename(L, -1, tb[i].name);
        sq_newslot(L, -3, 0);
    }
    sq_pushstring(L, name, -1);
    func_00118F30(L);
    sq_pushstring(L, base, -1);
    func_0011A500(L, -2);
    func_00119B80(L, -2);
    sq_newslot(L, -3, 0);
    sq_settop(L, top);
    return 0;
    }
    sq_settop(L, top);
    return -1;
}
/* declare_stream was func_0015D100 (address 0x0015D100); evidence: analysis/naming/names.csv */
