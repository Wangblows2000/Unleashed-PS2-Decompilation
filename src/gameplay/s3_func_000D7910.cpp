#include "common.h"
extern "C" f32 func_000D7910(f32 a, f32 b, f32 c) {
    if (a > b) {
        a -= c;
        if (a < b) a = b;
    } else if (a < b) {
        a += c;
        if (a > b) a = b;
    }
    return a;
}
