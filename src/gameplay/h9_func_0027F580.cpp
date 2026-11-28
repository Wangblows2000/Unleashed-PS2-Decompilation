#include "common.h"
class H9Virt_0027F580 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); s32 cnt; };
extern "C" void func_0027F580(H9Virt_0027F580* self) {
    if (self->cnt == 0) {
        self->v10();
    }
    self->cnt = self->cnt + 1;
}
