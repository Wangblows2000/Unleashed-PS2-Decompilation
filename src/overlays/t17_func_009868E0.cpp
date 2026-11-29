#include "common.h"
class UnkVirt_009868E0 {
public:
    virtual ~UnkVirt_009868E0();
    u16 u4;
    s16 u6;
};
inline void release_009868E0(UnkVirt_009868E0*& p) {
    UnkVirt_009868E0* q = p;
    if (q) {
        if (q->u4 != 0) {
            if (--q->u6 == 0) delete q;
        }
        p = 0;
    }
}
struct O_009868E0 { u8 u0[0xDE0]; UnkVirt_009868E0* uDE0[0x40]; UnkVirt_009868E0* uEE0[0x20]; UnkVirt_009868E0* uF60; };
extern "C" void func_009868E0(O_009868E0* s) {
    for (s32 i = 0; i < 3; i++) {
        release_009868E0(s->uDE0[i]);
        release_009868E0(s->uEE0[i]);
    }
    release_009868E0(s->uF60);
}
