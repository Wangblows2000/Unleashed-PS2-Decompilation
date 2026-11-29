#include "common.h"
struct E20 { s32 v; char pad[16]; };
struct G { char p[0x419C]; E20 tab[1][30]; };
extern "C" s32 D_0076062C[];
extern "C" s32 D_00760630[];
extern "C" void func_0036A1A0(void*, u16, s32*, u16*, s32*);
extern "C" G* func_00420340();
extern "C" s32 func_0036CAC0(void*, u16);
extern "C" void func_0036CA30(void*, u16, s32);
static inline s32 getf(s32 a, s32 b) {
    if (a < D_0076062C[0] || a > D_00760630[0]) return 0;
    if (b < 0 || b > 29) return 0;
    return func_00420340()->tab[a][b].v;
}
static inline void setf(s32 a, s32 b, s32 v) {
    if (a < D_0076062C[0] || D_00760630[0] < a) return;
    if (b < 0 || b >= 30) return;
    func_00420340()->tab[a][b].v = v;
}
extern "C" void func_00369F60(void* t, u16 id) {
    if (id == 0) return;
    s32 a = 0;
    s32 c = 0;
    u16 b = 0;
    func_0036A1A0(t, id, &a, &b, &c);
    if (!getf(a, b) && id < 0x6D) setf(a, b, 2);
    if (!func_0036CAC0(t, id)) func_0036CA30(t, id, 1);
}
