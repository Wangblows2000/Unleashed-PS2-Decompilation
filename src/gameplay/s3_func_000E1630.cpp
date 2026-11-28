#include "common.h"
extern "C" int func_000E1630(u32 x) {
    if (x) {
        for (int i = 0; i < 32; i++)
            if (x & (1 << i)) return i + 1;
    }
    return 0;
}
