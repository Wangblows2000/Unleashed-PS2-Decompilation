// near miss: 4/40, bool temps not materialised (andi 0xFF, sltu), beqz+nop vs beql
#include "common.h"

extern "C" f32 D_008700D0;
extern "C" void func_002676B0(void*, s32);

struct S00273300 {
    char pad0[0x36];
    u8 b36 : 1;
    u8 b36x : 7;
    char pad37[0x47 - 0x37];
    u8 b47;
    char pad48[0x64 - 0x48];
    f32 f64;
};

struct O00273300 {
    char pad0[0x37C];
    u8 b37C;
    char pad37D[0x14B0 - 0x37D];
    f32 f14B0;
};

class Obj00273300 : public S00273300 {
public:
    bool IsBusy() { return f64 > 0.0f || b47 == 1; }
    bool CanAct() { return b36; }
    bool Try(O00273300* o) {
        bool busy = IsBusy();
        if (busy) {
            return false;
        }
        if (o->b37C != 1 && !(o->f14B0 < D_008700D0)) {
            return false;
        }
        bool act = CanAct();
        if (act) {
            func_002676B0(this, 0x17);
            return true;
        }
        return false;
    }
};

extern "C" bool func_00273300(Obj00273300* s, O00273300* o) {
    return s->Try(o);
}
