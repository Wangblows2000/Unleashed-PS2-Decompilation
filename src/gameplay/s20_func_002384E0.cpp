#include "common.h"
extern "C" u8 func_00229D90(void* p);
extern "C" void func_00238F00(void* p, void* q);
extern "C" void func_00238F60(void* p, void* q);
extern "C" u8 func_002384E0(char* self, void* a, void* b, void* c) {
    u8 r = func_00229D90(*(void**)(self + 8));
    func_00238F60(self, a);
    func_00238F00(self, b);
    func_00238F00(self, c);
    return r;
}
