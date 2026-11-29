#include "common.h"
extern "C" char D_007F0FC0[];
extern "C" char D_007F0FD0[];
extern "C" char D_007EFED8[];
extern "C" void func_003B1FD0(void* p, const char** names, const char* s);
extern "C" void func_003B1D20(char* self) {
    const char* names[3] = { D_007F0FC0, D_007F0FD0, 0 };
    func_003B1FD0(*(void**)(self + 0x50), names, D_007EFED8);
}
