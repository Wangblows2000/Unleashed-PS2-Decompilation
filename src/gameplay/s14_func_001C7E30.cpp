#include "common.h"
struct S14Self { char pad[0x170]; void* f170; };
struct S14A { char pad[0x10]; void* f10; void* f14; };
extern char D_007B9B38[];
extern char D_007B9B40[];
extern "C" s32 func_00681890(void*, void*);
extern "C" void func_001E5660(void*);
extern "C" s32 func_001C7E30(S14Self* self, S14A* a) {
    if (!func_00681890(a->f10, D_007B9B38) && !func_00681890(a->f14, D_007B9B40)) {
        func_001E5660(self->f170);
    }
    return 1;
}
