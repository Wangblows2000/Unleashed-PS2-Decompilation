#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
struct S14Src { char pad[0x114]; void* f114; char pad2[0x170-0x118]; void* f170; };
struct S14Src2 { char pad[0x170]; S14Src* f170; };
extern "C" C_0084A2C0 func_00183720(void*);
extern "C" s32 func_00167510(void*, s32*, f32*, s32);
extern "C" f32 func_00167660(s32);
extern "C" void func_0016F6F0(void*, C_0084A2C0*, f32);
extern f32 D_00872F04;
extern "C" s32 func_001C83E0(void* self, S14Src2* a) {
    C_0084A2C0 t = func_00183720(a->f170);
    s32 i;
    f32 f;
    f32 r;
    if (func_00167510(a->f170->f114, &i, &f, 0xB6)) r = f * func_00167660(i);
    else r = D_00872F04;
    func_0016F6F0(self, &t, r);
    return 0;
}
