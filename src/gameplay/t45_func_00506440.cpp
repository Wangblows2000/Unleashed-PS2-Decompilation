#include "common.h"
class CO_000FE1A0_000FD0C0 { public: char pad[0x30]; CO_000FE1A0_000FD0C0(void* src); ~CO_000FE1A0_000FD0C0(); };
struct S506440 { char pad[0x70]; s32 a; s32 b; char pad2[8]; s32 c; };
extern "C" const s32 D_00815CA0[];
extern "C" char* D_00872CE8;
extern "C" void* func_000FDA10(void* p, int i);
extern "C" void func_00506620(S506440* s);
extern "C" S506440* func_00506440(S506440* s) {
    s->c = D_00815CA0[0];
    {
        CO_000FE1A0_000FD0C0 x(D_00872CE8 + 0xCC);
        CO_000FE1A0_000FD0C0 y(func_000FDA10(&x, 6));
        s->a = 0;
        s->b = 0;
    }
    func_00506620(s);
    return s;
}
