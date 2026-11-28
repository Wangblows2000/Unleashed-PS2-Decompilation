#include "common.h"
class B248490 { public: char pad[0x128]; virtual void v0(); virtual f32 v1(s32 a, s32 b, void* c, s32 d); };
struct S248490 { char pad[0x19E0]; B248490 b; };
extern "C" s32 func_001EF220(void* s);
extern "C" u8 func_00248490(S248490* s, s32 x) {
    char* p = (char*)s; if (s) p += 0x20;
    s32 a = func_001EF220(s);
    f32 f = s->b.v1(a, x, p, 1);
    s32 r = 1;
    if (f <= 0.0f) r = 0;
    return (u8)r;
}
