#include "common.h"
class CVector_ENM_DAY {
public:
    f32 x, y, z;
    virtual ~CVector_ENM_DAY() {}
};
struct P9236A0 { f32 x, y, z; P9236A0(const CVector_ENM_DAY& v) : x(v.x), y(v.y), z(v.z) {} };
struct O9236A0 {
    u8 pad0[0x4D0];
    u8 unk4D0[0x9A8 - 0x4D0];
    s32 unk9A8;
    u8 pad9AC[0x9D0 - 0x9AC];
    s32 unk9D0;
    f32 unk9D4;
    u8 unk9D8;
    u8 pad9D9[3];
    f32 unk9DC;
    u8 pad9E0[0x170C - 0x9E0];
    s32 unk170C;
};
extern "C" f32 func_001EC4E0(f32 r);
extern "C" CVector_ENM_DAY func_001F9D00(void* src);
extern "C" s32 func_002C5D30(s32 id, const P9236A0* p, s32 a, s32 b, f32 c);
extern "C" void func_009236A0(O9236A0* self) {
    self->unk9A8 = 0;
    self->unk9D0 = 0;
    self->unk9D4 = func_001EC4E0(90.0f);
    self->unk9D8 = 0;
    self->unk9DC = func_001EC4E0(30.0f);
    func_001F9D00(self->unk4D0);
    if (self->unk170C < 0) {
        P9236A0 p(func_001F9D00(self->unk4D0));
        self->unk170C = func_002C5D30(0x132AE, &p, 0, 0, 0.0f);
    }
}
