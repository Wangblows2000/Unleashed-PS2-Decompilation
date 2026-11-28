#include "common.h"
extern "C" int func_00119AD0(void* p);
extern "C" int func_00119080(void* p, int a);
extern "C" int func_001F3690(void* a, int** b);
extern "C" int func_001F39C0(void* a, int* b, int c);
struct L { int n; void* o; };
extern "C" int func_001F3F50(void* self) {
    L loc;
    int* q;
    loc.n = func_00119AD0(self);
    loc.o = self;
    int r = loc.n > 0 ? func_00119080(self, 1) : -1;
    if (r == 0x0A000020) {
        int ok = func_001F3690(&loc, &q);
        if (ok) return ok;
        return func_001F39C0(&loc, q, *q);
    }
    return -1;
}
