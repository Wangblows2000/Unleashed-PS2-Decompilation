#include "common.h"
extern "C" s32 func_006B17A0(void*);
struct E0031D380 { s32 r; void* p; char pad[0x1C]; };
struct S0031D380 { char pad[0x24]; E0031D380 e[1]; };
extern "C" void func_0031D380(S0031D380* self, s32 i) {
    self->e[i].r = func_006B17A0(self->e[i].p);
}
