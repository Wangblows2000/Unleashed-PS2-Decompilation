#include "common.h"
extern "C" int D_00872F48;
extern "C" void func_001ECFC0(int a, void* b);
extern "C" void func_000D6BF0(void* p);
class UnkVirt_003EDDE0 { public: virtual ~UnkVirt_003EDDE0(); };
class UnkVirt_003EDDE1 { public: virtual ~UnkVirt_003EDDE1(); u16 f4; s16 f6; };
static inline void dd(UnkVirt_003EDDE0* t) { if (t) delete t; }
struct Own { UnkVirt_003EDDE1* a; UnkVirt_003EDDE0* b; };
extern "C" Own* func_003EDDE0(Own* self, s16 flag) {
    if (self) {
        if (self->b) {
            func_001ECFC0(D_00872F48, self->b);
            if (self->b) {
                delete self->b;
                self->b = 0;
            }
        }
        UnkVirt_003EDDE1* a = self->a;
        if (a) {
            if (a->f4) {
                a->f6--;
                if (a->f6 == 0) delete a;
            }
            self->a = 0;
        }
        if (flag > 0) func_000D6BF0(self);
    }
    return self;
}
