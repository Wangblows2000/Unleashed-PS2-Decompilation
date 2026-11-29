#include "common.h"
extern "C" void func_0053B630(void* a, void* b);
extern "C" void func_00539FB0(void (**p)(), void (**e)(), void* a, void* b) {
    void (**q)() = p;
    if (q < e) {
        do {
            (*q)();
            q++;
        } while (q < e);
    }
    func_0053B630(a, b);
}
