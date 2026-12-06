#include "common.h"
extern "C" int func_00119AD0(void* p);
extern "C" int func_00119080(void* p, int a);
extern "C" int getVarInfo(void* a, int** b);
extern "C" int setVar(void* a, int* b, int c);
struct L { int n; void* o; };
extern "C" int func_001F3F50(void* self) {
    L loc;
    int* q;
    loc.n = func_00119AD0(self);
    loc.o = self;
    int r = loc.n > 0 ? func_00119080(self, 1) : -1;
    if (r == 0x0A000020) {
        int ok = getVarInfo(&loc, &q);
        if (ok) return ok;
        return setVar(&loc, q, *q);
    }
    return -1;
}
