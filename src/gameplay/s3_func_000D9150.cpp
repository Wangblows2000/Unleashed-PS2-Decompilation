#include "common.h"
extern "C" f32 D_008709A8, D_008709AC, D_008709B4, D_0087006C;
extern "C" f32 func_000D9150() {
    f32 a = D_008709A8;
    f32 b = D_008709AC;
    if (b != a) {
        D_008709A8 = b;
        a = b;
        D_008709B4 = D_0087006C * b;
    }
    return a;
}
