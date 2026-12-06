#include "common.h"
extern "C" u8 D_0075D550[];
extern "C" u8 D_0075D560[];
struct S;
extern "C" void func_000D2990(void*, S*, s32, void*, s32);
struct S { char pad[0x140]; char m140[0x184 - 0x140]; u8 b184; u8 b185; char pad186[2]; s32 n188; volatile s32 n18C; };
extern "C" void NepsTask_vfunc02(S* s) {
    if (s->b184 == 0) {
        func_000D2990(s->m140, s, 5, D_0075D550, 1000);
    } else if (s->b185 == 1) {
        func_000D2990(s->m140, s, s->n188, D_0075D560, s->n18C);
    }
}
/* NepsTask_vfunc02 was func_00242E50 (address 0x00242E50); evidence: analysis/naming/names.csv */
