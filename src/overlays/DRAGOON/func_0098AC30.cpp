#include "common.h"
struct E { u8 b[0x2C]; };
struct It { E* p; };
extern "C" It* func_0098AC30(It* s) {
    ++s->p;
    return s;
}
