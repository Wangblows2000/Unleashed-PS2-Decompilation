#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
struct S { char pad[0x190]; f32 rate; char pad2[0x19C - 0x194]; s32 id; s32 max; s32 cur; f32 acc; s32 id2; };
extern "C" f32 D_008723C4;
extern "C" void func_00479B00(S* s, s32 id, s32 cur);
extern "C" C_0084A2C0 func_0047A770(S* s);
extern "C" void func_00479B60(S* s, s32 id, const C_0084A2C0& v);
extern "C" void func_00479A10(S* s) {
    if (s->id >= 0 && s->cur < s->max) {
        s->acc += s->rate;
        if (D_008723C4 < s->acc) {
            s->cur++;
            s->acc = 0.0f;
            func_00479B00(s, s->id, s->cur);
        }
    }
    if (s->id2 >= 0) {
        func_00479B60(s, s->id2, func_0047A770(s));
    }
}
