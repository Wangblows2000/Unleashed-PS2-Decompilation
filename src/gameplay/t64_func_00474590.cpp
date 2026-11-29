#include "common.h"
class UnkVirt_00474590 {
public:
    virtual ~UnkVirt_00474590();
    u16 managed;
    s16 ref;
    void release() {
        if (managed) {
            if (--ref == 0) delete this;
        }
    }
};
struct S { char pad[0x668]; s32 id[3]; UnkVirt_00474590* obj[3]; };
extern "C" void func_0023AF60(S* s, s32 id);
extern "C" void func_00474590(S* s) {
    for (s32 i = 0; i < 3; i++) {
        func_0023AF60(s, s->id[i]);
        if (s->obj[i]) {
            s->obj[i]->release();
            s->obj[i] = 0;
        }
    }
}
