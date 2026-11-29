#include "common.h"
struct E14 { s32 v; char pad[0x10]; };
struct G420340 {
    char pad0[0x35A8];
    s32 a[0x240];
    s32 b[7][11];
    char pad1[0x419C - 0x3FDC];
    E14 c[8][30];
};
extern "C" G420340* func_00420340();
extern "C" u32 func_0036A100(void* self, s32 id);
extern "C" s32 D_0076062C[];
extern "C" s32 D_00760630[];
extern "C" s32 D_00760554[];
extern "C" s32 D_00760558[];
static inline s32 getA(s32 id) {
    if (id < D_0076062C[0] || id > D_00760630[0]) return 0;
    return func_00420340()->a[id];
}
static inline s32 getB(s32 id, s32 j) {
    if (id < 0 || id > 6) return 0;
    if (j < D_00760554[0] || j > D_00760558[0]) return 0;
    return func_00420340()->b[id][j];
}
static inline s32 getC(s32 id, s32 k) {
    if (id < D_0076062C[0] || id > D_00760630[0]) return 0;
    if (k < 0 || k > 29) return 0;
    return func_00420340()->c[id][k].v;
}
extern "C" u16 func_00368AF0(void* self, s32 id) {
    u16 r;
    if (id < D_0076062C[0] || id > D_00760630[0]) return 0;
    r = 0;
    if (id != 7) {
        if (getA(id) == 2) {
            r |= 1;
            for (s32 j = 3; j <= 10; j++) {
                if ((u32)(getB(id, j) - 2) < 2) {
                    r |= 8;
                    break;
                }
            }
        }
    }
    u16 n = func_0036A100(self, id);
    for (s32 k = 0; k < n; k++) {
        s32 v = getC(id, k);
        if (v == 2) {
            r |= 0x12;
            break;
        }
        if (v == 1) r |= 2;
    }
    if (id != 7) {
        s32 v = getB(id, 2);
        if ((u32)(v - 2) < 2) r |= 0x24;
        else if (v == 1) r |= 4;
    }
    return r;
}
