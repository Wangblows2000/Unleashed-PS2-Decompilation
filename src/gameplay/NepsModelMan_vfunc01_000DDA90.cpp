#include "common.h"
extern "C" void* func_000D6BD0(int);
extern "C" void NeParticle_Model_Construct(void*);
extern "C" char D_0084A3A0[];
extern "C" char* NepsModelMan_vfunc01() {
    char* o;
    void* r = func_000D6BD0(0x28);
    o = (char*)r;
    if (r) {
        NeParticle_Model_Construct(o);
        *(void**)(o + 0x24) = D_0084A3A0;
    }
    return o;
}
/* NepsModelMan_vfunc01 was func_000DDA90 (address 0x000DDA90); evidence: analysis/naming/names.csv */
