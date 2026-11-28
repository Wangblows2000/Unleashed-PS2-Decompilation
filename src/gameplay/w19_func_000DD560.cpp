#include "common.h"
struct M { u8 pad[0x1C]; void* h; };
extern M* D_00872D68;
extern "C" void func_000DD9C0(void* h);
extern "C" void func_000DD560() {
    if (D_00872D68) {
        if (D_00872D68->h) func_000DD9C0(D_00872D68->h);
    }
}
