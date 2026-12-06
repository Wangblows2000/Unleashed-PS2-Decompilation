// near miss: 23/66, argc==2 path matches; argc==3 path CSEs (u16) index
#include "common.h"
extern "C" int func_00119AD0(void* L);
extern "C" void sq_getinteger(void* L, int i, int* out);
extern "C" u8* func_00420340();
struct P5Tbl { u8 pad[0x363D]; u8 f[32]; void Set(u16 i, bool v) { f[i] = v; } };
static inline void p5_store(u16 i, bool v) { func_00420340()[0x363D + i] = v; }
static inline void p5_set(int t, int v) {
    u16 i = t;
    if ((int)i >= 0) {
        if ((int)i >= 32) return;
        p5_store(t, v != 0);
    }
}
extern "C" int func_00369440(void* self, void* L) {
    int n = func_00119AD0(L);
    if (n == 3) {
        int x = 0;
        if (n >= 2) sq_getinteger(L, 2, &x);
        int t = x;
        int y = 0;
        if (n >= 3) sq_getinteger(L, 3, &y);
        p5_set(t, y);
        return 0;
    }
    if (n == 2) {
        int x = 0;
        if (n >= 2) sq_getinteger(L, 2, &x);
        int t = x;
        p5_set(t, 1);
        return 0;
    }
    return -1;
}
