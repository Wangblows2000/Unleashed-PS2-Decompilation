#include "common.h"
extern "C" void func_001F94C0(void*);
class C_0086F788 {
public:
    f32 x, y, z;
    C_0086F788() { func_001F94C0(this); }
    virtual ~C_0086F788() {}
};
struct Q { u8 b[0x40]; };
struct S { u8 p0[0x4D0]; Q m4D0; u8 p1[0x520 - 0x510]; C_0086F788 v520; u8 p2[0x594 - 0x530]; s32 h594; u8 p3[0x1054 - 0x598]; s32 idx; };
extern "C" Q D_007C2DE0;
extern "C" char D_0098DF68[];
extern "C" char D_0098DF78[];
extern "C" char D_0098E240[];
extern "C" void func_001FA490(Q*, const Q*);
extern "C" s32 func_00681890(const char*, const char*);
extern "C" s32 func_0039CCF0(s32, const char*, Q*, Q*);
extern "C" C_0086F788 func_001F9D00(const Q&);
extern "C" C_0086F788 func_00986110(C_0086F788& a, const C_0086F788& b);
extern "C" void func_00985D40(S*, s32, C_0086F788*);
static inline void blk(S* s, s32 a, Q& m, C_0086F788& v, char* n) {
    if (!(s->h594 && func_00681890(n, D_0098E240) && func_0039CCF0(s->h594, n, &m, &s->m4D0))) {
        func_001FA490(&m, &s->m4D0);
    }
    func_00986110(v, func_001F9D00(m));
    func_00985D40(s, a, &v);
}
extern "C" void func_00985E30(S* s, s32 a) {
    Q m;
    func_001FA490(&m, &D_007C2DE0);
    C_0086F788 v;
    switch (s->idx) {
    case 0:
        blk(s, a, m, v, D_0098DF68);
        break;
    case 1:
        blk(s, a, m, v, D_0098DF78);
        break;
    case 2:
        blk(s, a, m, v, D_0098DF78);
        blk(s, a, m, v, D_0098DF68);
        break;
    default:
        func_00985D40(s, a, &s->v520);
        break;
    }
}
