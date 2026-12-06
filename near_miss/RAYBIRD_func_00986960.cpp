// near miss: 26/37, case-2 store not moved into b delay slot, one extra word
#include "common.h"
struct S_00986960 {
    char pad0[0xC8]; f32 mC8; char padCC[0x994 - 0xCC]; s32 m994; char pad998[0xA40 - 0x998]; f32 mA40;
    char padA44[0xC6C - 0xA44]; s32 mC6C; s32 mC70;
};
extern "C" void func_0098AA40(S_00986960* s, s32 m);
static inline s32 Sub(S_00986960* s) {
    s32 m = 1;
    if (s->m994 == 1) {
        if (s->mC8 == s->mA40) m = 3; else m = 2;
    } else if (s->m994 == 2) {
        m = 3;
    }
    return m;
}
extern "C" void func_00986960(S_00986960* s) {
    s32 st = s->mC6C;
    s32 m = -1;
    if (st == 4) st = s->mC70;
    switch (st) {
    case 0:
    case 2:
        m = Sub(s);
        break;
    case 1:
        m = 4;
        break;
    }
    func_0098AA40(s, m);
}
