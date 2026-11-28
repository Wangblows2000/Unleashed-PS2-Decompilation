#include "common.h"
class H6G;
extern H6G* D_00872F70;
extern "C" s32 func_001F5280(void* a, void* b);
extern "C" void func_00119B60(H6G* a, s32 b);
extern "C" s32 func_001F5230(void* a0, void* a1) {
    if (func_001F5280(a0, a1) != 0) {
        func_00119B60(D_00872F70, 2);
        return 1;
    }
    func_00119B60(D_00872F70, 1);
    return 0;
}
