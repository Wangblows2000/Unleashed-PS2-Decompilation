#include "common.h"
struct HH { u32 flags; void* p; };
extern "C" HH* func_00157790(void*, int);
extern "C" HH* func_00157770(void*, int);
extern "C" void func_00135B70(void*, void*);
extern "C" int sq_throwerror(void*, void*);
extern "C" void func_00156B10(void*, HH*, HH*, HH*, int);
extern "C" void func_001575E0(void*, int);
extern "C" u8 D_007AAAB0[], D_007AAC40[];
extern "C" int sq_newslot(char* self, int idx, int a2) {
    if (*(int*)(self + 0x30) - *(int*)(self + 0x34) < 3) {
        func_00135B70(self, D_007AAAB0);
        return -1;
    }
    HH* r2;
    HH* r;
    if (idx >= 0) r = func_00157790(self, idx + *(int*)(self + 0x34) - 1);
    else r = func_00157770(self, idx);
    u32 f = r->flags;
    if (f == 0xA000020 || f == 0x8004000) {
        r2 = func_00157770(self, -2);
        if (r2->flags == 0x1000001) {
            return sq_throwerror(self, D_007AAC40);
        }
        a2 = a2 != 0;
        func_00156B10(self, r, r2, func_00157770(self, -1), a2);
        func_001575E0(self, 2);
    }
    return 0;
}
/* sq_newslot was func_00119B90 (address 0x00119B90); evidence: analysis/naming/names.csv */
