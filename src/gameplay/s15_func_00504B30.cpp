#include "common.h"
extern void (*D_00873C04)(void);
extern "C" void func_006A62E0(int);
extern "C" int func_00504B30(void) {
    if (D_00873C04) D_00873C04();
    func_006A62E0(0);
    asm("sync");
    asm("ei");
    return 0;
}
