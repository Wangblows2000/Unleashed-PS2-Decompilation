#include "common.h"
struct S_0012D710 { int type; char pad[0xC]; char f10[8]; int f18; };
extern "C" u8 D_007AB430[];
extern "C" int func_0013C050(void*);
extern "C" void func_00126960(void*, void*);
static inline bool skip(S_0012D710* s, int t) {
    return s->f18 == 10 || t == 0 || t == 0x7D || t == 0x3B;
}
extern "C" void SQCompiler_OptionalSemicolon(S_0012D710* s) {
    int t = s->type;
    if (t == 0x3B) {
        s->type = func_0013C050(s->f10);
        return;
    }
    if (!skip(s, t)) func_00126960(s, D_007AB430);
}
/* SQCompiler_OptionalSemicolon was func_0012D710 (address 0x0012D710); evidence: analysis/naming/names.csv */
