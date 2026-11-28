#include "common.h"
class H6G;
extern H6G* D_00872F80;
extern "C" void* func_000D6BD0(s32 n);
extern "C" void* func_001F7750(void* p);
extern "C" void func_001F76C0(void) {
    if (D_00872F80 == 0) {
        void* p = func_000D6BD0(0x5B0);
        if (p != 0) {
            p = func_001F7750(p);
        }
        D_00872F80 = (H6G*)p;
    }
}
