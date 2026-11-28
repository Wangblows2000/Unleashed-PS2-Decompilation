#include "common.h"
extern "C" int func_00119AD0(void* p);
extern "C" int func_00119080(void* p, int a);
extern "C" int func_001F37D0(void* a, int** b, int* c);
extern "C" int func_001F3CE0(void* a, int* b, int c);
struct L { int n; void* o; };
extern "C" int func_001F40E0(void* self) {
    L loc;
    int* q;
    int w;
    loc.n = func_00119AD0(self);
    loc.o = self;
    int r = loc.n > 0 ? func_00119080(self, 1) : -1;
    if (r == 0x0A008000) {
        int ok = func_001F37D0(&loc, &q, &w);
        if (ok) return ok;
        return func_001F3CE0(&loc, q, w);
    }
    return -1;
}
