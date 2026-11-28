#include "common.h"
extern "C" void* D_008730C4;
extern "C" void func_000E4B00(void* self, void* d);
struct H12Obj3170 { char pad[0x650]; s32 f650; };
extern "C" void func_002F3170(H12Obj3170* self) {
    if (self->f650 == 0) {
        if (D_008730C4 != 0) {
            func_000E4B00(self, D_008730C4);
            self->f650 = 1;
        }
    }
}
