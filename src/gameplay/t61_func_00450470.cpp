#include "common.h"
extern "C" void func_004D6FD0(void* p);
extern "C" void func_003400B0(void* p);
extern "C" f32 func_0067B168();
extern "C" void func_002184A0(void* p, f32 a, f32 b, f32 c);
struct S { char pad[0xA0]; u8 bA0; char pad2[3]; char oA4[0x30]; char oD4[0x30]; void* p104; char pad3[4]; void* p10C; };
extern "C" void func_00450470(S* s) {
    if (s->p10C) func_004D6FD0(s->p10C);
    if (s->bA0 == 1) func_002184A0(s->oA4, 1.17549435e-38f, 3.40282347e+38f, func_0067B168());
    func_002184A0(s->oD4, 1.17549435e-38f, 3.40282347e+38f, func_0067B168());
    if (s->p104) func_003400B0(s->p104);
}
