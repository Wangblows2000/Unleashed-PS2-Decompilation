#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
class CVector_PHOENIX {
public:
    f32 x, y, z;
    CVector_PHOENIX(const CVector_PHOENIX& o) { func_001F9760(this, &o); }
    virtual ~CVector_PHOENIX() {}
};
extern "C" void func_00987CA0(void* s);
extern "C" void func_0098AA60(void* s);
extern "C" u32 func_00988E10(void* s);
extern "C" void func_00995B40(void* s, s32 a, s32 b, s32 c);
struct T16O7B40 { u8 pad[0xA50]; f32 ua50; u8 pad2[0xB50 - 0xA54]; CVector_PHOENIX ub50; u8 pad3[0xC48 - 0xB60]; f32 uc48; };
extern "C" void func_00997B40(T16O7B40* s, f32 dt) {
    CVector_PHOENIX v(s->ub50);
    func_00987CA0(s);
    s->ua50 = s->ua50 + dt;
    s->uc48 = s->uc48 + dt;
    func_0098AA60(s);
    if (s->uc48 >= (f32)func_00988E10(s)) {
        s->uc48 = 0.0f;
        s->ua50 = 0.0f;
        func_00995B40(s, 0, 4, 1);
    }
}
