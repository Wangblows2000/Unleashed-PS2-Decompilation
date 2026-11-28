#include "common.h"
struct M { u8 pad[0x1C]; void* h; };
extern M* D_00872D68;
extern "C" void func_000DD850(void* h, void* a);
extern "C" void func_000DD520(void* a) {
    if (D_00872D68) {
        if (D_00872D68->h) func_000DD850(D_00872D68->h, a);
    }
}
