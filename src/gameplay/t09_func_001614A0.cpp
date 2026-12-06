#include "common.h"
struct Tm { s32 state; char pad[8]; f32 t; u8 done; char pad2[7]; f32 start; f32 end; };
extern "C" f32 func_001EC500(f32 x);
extern "C" f32 func_001619E0(char* self, Tm* tm, f32 b);
enum Dir { D0, D1 };
extern "C" void CNNExtractMotion_vfunc03(void* p, Dir f);
extern "C" void func_001614A0(char* self, s32 flag, Tm* tm, f32 a, f32 b) {
    tm->t += func_001EC500(a * func_001619E0(self, tm, b));
    f32 e = tm->end;
    if (tm->t < e) return;
    if (tm->state & 1) {
        tm->t = tm->start + (tm->t - e);
        CNNExtractMotion_vfunc03(self + 0x20, flag ? D0 : D1);
    } else {
        tm->t = e;
        tm->state = 8;
    }
    tm->done = 1;
}
