#include "common.h"
struct O32 { char pad[0x1FB70]; void* f; };
extern "C" void* Heap_Alloc(s32, s32, s32, s32);
extern "C" void func_0067EB10(void*, void*, s32);
extern "C" s32 func_0034E540(O32* self) {
    if (self->f == 0) {
        self->f = Heap_Alloc(0x1FB70, 0, 0, 0);
    }
    if (self->f) {
        func_0067EB10(self->f, self, 0x1FB70);
        return 1;
    }
    return 0;
}
