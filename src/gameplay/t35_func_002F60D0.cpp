#include "common.h"
extern "C" char* func_002F6100(char* self);
extern "C" f32 func_002F60D0(char* self) {
    char* p = func_002F6100(self);
    if (p == 0) {
        return *(f32*)(self + 0x94);
    }
    return *(f32*)(p + 0x20);
}
