#include "common.h"
struct S44U { char pad[0xF0]; void* f0; };
struct S44W { char pad[0x108]; S44U* p; };
extern "C" u8 D_007FBDD8[];
extern "C" u8 D_007FBBF8[];
extern "C" u8 D_007FBC28[];
extern "C" void func_00681230(void*, void*, u32);
extern "C" void func_00218D20(void*, void*, void*, void*);
extern "C" void func_0045A140(S44W* self, f32 v) {
    char tmp[0x20];
    func_00681230(tmp, D_007FBDD8, (u32)v);
    func_00218D20(self->p->f0, D_007FBBF8, D_007FBC28, tmp);
}
