#include "common.h"
extern "C" void* func_00164070(void);
extern "C" s32 func_00185D50(void* p);
extern "C" void func_00185D00(void* p);
extern "C" void func_001E3FE0(void* p);
extern "C" void func_00176E00(void* p);
extern "C" void func_00393E90(void* a0) {
    void* s = func_00164070();
    if (func_00185D50(s) != 0) {
        func_00185D00(s);
    }
    func_001E3FE0(s);
    func_00176E00(a0);
}
