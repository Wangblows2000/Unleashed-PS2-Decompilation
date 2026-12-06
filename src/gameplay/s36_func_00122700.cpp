#include "common.h"
struct S36R { char pad[0x20]; s32 f20; };
struct S36A { char pad[0x14]; s32 f14; char pad1[0x1C-0x18]; void* f1C; char pad2[0x24-0x20]; s32 f24; char pad3[0x54-0x28]; u8 f54; char pad4[3]; char* f58; };
extern "C" void func_001227D0(void*);
extern "C" S36R* func_0013EAD0(char*);
extern "C" void SQInstance_Construct(S36R*, s32, S36A*, char*);
extern "C" S36R* func_00122700(S36A* self) {
    if (self->f54 == 0) {
        self->f54 = 1;
        if (self->f1C) func_001227D0(self->f1C);
    }
    s32 v = self->f14;
    s32 n = self->f24;
    s32 idx = n ? n - 1 : 0;
    s32 j = idx << 3;
    s32 b = (s32)self->f58 + 0x34;
    char* e = (char*)(b + j);
    S36R* r = func_0013EAD0(e);
    if (r) SQInstance_Construct(r, v, self, e);
    if (self->f58) r->f20 = (s32)r + ((s32)e - (s32)self->f58);
    return r;
}
