#include "common.h"
class UnkVirt_00392200 { public: virtual ~UnkVirt_00392200(); u16 pad4; s16 h6; };
class P { public: virtual ~P(); u16 h4; s16 h6; };
struct O { char pad[0x1C]; void* v1c; char pad2[0x48 - 0x20]; void* v48; char pad3[0x1B4 - 0x4C]; P* r; };
extern "C" u8 D_00855DC0[];
extern "C" u8 D_00855DF0[];
extern "C" void Gimmick_Destruct(void* a, int n);
extern "C" void func_000D6BF0(void* a);
extern "C" O* GimRestartObject_Destruct(O* self, s16 flag) {
    if (self) {
        self->v1c = D_00855DC0;
        self->v48 = D_00855DF0;
        P* r = self->r;
        if (r) {
            if (r->h4) {
                r->h6--;
                if (r->h6 == 0) delete r;
            }
            self->r = 0;
        }
        Gimmick_Destruct(self, 0);
        if (flag > 0) func_000D6BF0(self);
    }
    return self;
}
/* GimRestartObject_Destruct was func_00392200 (address 0x00392200); evidence: analysis/naming/names.csv */
