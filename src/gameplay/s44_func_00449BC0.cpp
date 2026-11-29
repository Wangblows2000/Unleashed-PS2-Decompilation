#include "common.h"
class S44M { public: virtual void v0(s32 f); u16 pad4; s16 rc; };
struct S44N { char pad[0x20]; S44M* e[4]; };
extern "C" void func_00449BC0(S44N* self) {
    s32 i;
    for (i = 0; i < 4; i++) {
        S44M* p = self->e[i];
        if (p) {
            if (p->pad4 != 0) {
                p->rc = p->rc - 1;
                if (p->rc == 0) {
                    if (p) p->v0(1);
                }
            }
            self->e[i] = 0;
        }
    }
}
