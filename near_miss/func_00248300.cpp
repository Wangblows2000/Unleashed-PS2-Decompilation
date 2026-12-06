// near miss: 46/63, second float test bc1tl vs bc1t+nop with separate else block
#include "common.h"
class B248300 {
public:
    char pad[0x128];
    virtual void v0();
    virtual f32 v1(s32 a, s32 b, void* c, s32 d);
    char pad12C[0x1A0 - 0x12C];
    u8 b1A0;
};
struct S248300 {
    char pad[0x14D0];
    B248300 a;
    char pad2[0x1830 - 0x14D0 - sizeof(B248300)];
    B248300 b;
};
extern "C" s32 func_001EF220(void* s);
extern "C" s32 func_001EF2D0(void* s);
extern "C" void func_002BD3D0(void* p, s32 x);
extern "C" s32 func_00248300(S248300* s, s32 x) {
    s32 r;
    if (x == 0) {
        char* p = (char*)s; if (s) p += 0x20;
        s32 a = func_001EF220(s);
        s32 b = func_001EF2D0(s);
        if (s->a.v1(a, b, p, 1) > 0.0f) r = s->a.b1A0; else r = 0;
    } else {
        func_002BD3D0(&s->b, *(s32*)((char*)s + 0x15E8));
        char* p = (char*)s; if (s) p += 0x20;
        s32 a = func_001EF220(s);
        s32 b = func_001EF2D0(s);
        r = (s->b.v1(a, b, p, 1) > 0.0f) ? s->b.b1A0 : 0;
    }
    return r;
}
