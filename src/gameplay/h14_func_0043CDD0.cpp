/*
 * func_0043CDD0 -- SLUS_218.46, 0x0043CDD0, 52 bytes. Calls func_0043CE10(self) then func_0043D0A0(self).
 */
#include "common.h"
extern "C" void func_0043CE10(void* self);
extern "C" void func_0043D0A0(void* self);
extern "C" void func_0043CDD0(void* self) {
    func_0043CE10(self);
    func_0043D0A0(self);
}
