#include "common.h"
struct G { char pad[0x1230]; s32 mode; };
extern "C" G* D_008730C4;
extern "C" s32 D_00871F78;
static inline f32 dir() {
    switch (D_008730C4->mode) {
    case 2: return -1.0f;
    case 3: return 1.0f;
    }
    return 0.0f;
}
static inline f32 adj(f32 f) {
    switch (D_00871F78) {
    case 0: return -f;
    case 1: return f;
    }
    return 0.0f;
}
extern "C" f32 func_003EC5F0() {
    return adj(dir());
}
