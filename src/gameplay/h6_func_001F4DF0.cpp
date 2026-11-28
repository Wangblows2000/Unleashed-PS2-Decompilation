#include "common.h"
class H6G;
extern H6G* D_00872F70;
extern "C" s32 func_001F5020(void);
extern "C" void func_00119840(H6G* a, s32 b, s32* out);
extern "C" void func_00119B60(H6G* a, s32 b);
extern "C" s32 func_001F4DF0(void) {
    s32 t = 0;
    if (func_001F5020() != 0) {
        func_00119840(D_00872F70, -1, &t);
        func_00119B60(D_00872F70, 1);
    }
    func_00119B60(D_00872F70, 1);
    return t;
}
