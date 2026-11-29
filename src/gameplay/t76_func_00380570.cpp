#include "common.h"
extern "C" void func_001F9760(void* d, void* s);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(void* p) { func_001F9760(this, p); }
    virtual ~C_0084A2C0() {}
};
struct S { char pad0[0x520]; char v520[0x10]; char pad530[0xB24 - 0x530]; s32 nB24; };
extern "C" s32 D_008713BC;
extern "C" s32 D_00873270;
extern "C" s32 func_002C5000(s32 a, s32 b, s32 c, s32 d);
extern "C" s32 func_002C5D30(s32 id, C_0084A2C0* v, s32 a, s32 b, f32 f);
extern "C" s32 func_00380570(S* s, s32 id, s32 flag) {
    if (D_008713BC == 0) return -1;
    C_0084A2C0 v(s->v520);
    if (flag != 0) {
        if (s->nB24 == -1) return -1;
        func_002C5000(D_00873270, s->nB24, id, -1);
        s->nB24 = -1;
    } else {
        f32 f = 0.0f;
        if (id == 0x23FAE) f = 100.0f;
        return func_002C5D30(id, &v, 0, 0, f);
    }
    return -1;
}
