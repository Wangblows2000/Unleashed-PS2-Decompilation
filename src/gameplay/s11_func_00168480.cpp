#include "common.h"
class UnkVirt_00168480 { public: virtual void v0(); virtual void v1(); };
struct N { char pad[0x18]; UnkVirt_00168480* o; };
extern "C" void func_00169030(N** out, void* a, void* b);
extern "C" void func_00169360(void* a, N** b);
extern "C" void func_00168480(char* self, void* b) {
    N* it;
    func_00169030(&it, self + 0x1C, b);
    if ((char*)it != self + 0x20) {
        it->o->v1();
        N* t = it;
        func_00169360(self + 0x1C, &t);
    }
}
