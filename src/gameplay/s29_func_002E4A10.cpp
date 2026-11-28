#include "common.h"
extern "C" int func_00119AD0(void*);
extern "C" int func_0030A710(void*, void*, int);
extern "C" int func_000FE420(void*);
extern "C" void func_00116D20(void*, u8);
extern "C" int func_002E4A10(void* a, void* b) {
    void* x;
    if (func_00119AD0(b) == 2 && func_0030A710(&x, b, 2)) {
        func_00116D20(b, func_000FE420(x));
        return 1;
    }
    func_00116D20(b, 0);
    return 1;
}
