#include "common.h"
extern "C" int func_004059C0(int* p, int x) {
    switch (p[1]) {
    case 0: if (x == p[0]) return 1; break;
    case 1: if (x >= p[0]) return 1; break;
    case 2: if (x > p[0]) return 1; break;
    case 3: if (x <= p[0]) return 1; break;
    case 4: if (x < p[0]) return 1; break;
    }
    return 0;
}
