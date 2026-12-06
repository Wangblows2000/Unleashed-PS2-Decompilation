#include "common.h"
extern "C" void func_0028DF20(void* p);
extern "C" void* func_0028DEF0(int n, const char* f, int l);
extern "C" char D_008151A0[];
struct S12I { char pad[0x14]; void* f14; int f18; };
extern "C" void* CsdTexListPS2_EnsureBufferCapacity(S12I* s, int n) {
    if (s->f18 < n) {
        func_0028DF20(s->f14);
        s->f14 = func_0028DEF0(n, D_008151A0, 0x11F);
        s->f18 = n;
    }
    return s->f14;
}
/* CsdTexListPS2_EnsureBufferCapacity was func_004F68D0 (address 0x004F68D0); evidence: analysis/naming/names.csv */
