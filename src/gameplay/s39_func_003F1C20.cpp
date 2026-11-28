#include "common.h"
class R3 { public: virtual ~R3(); u16 f4; s16 f6; };
struct O { char p0[0x240]; R3* f240; };
extern "C" void func_00109270(O*);
extern "C" void func_00108F90(O*);
extern "C" void func_003F1C20(O* s) {
    func_00109270(s);
    func_00108F90(s);
    R3* p = s->f240;
    if (p) {
        if (p->f4) {
            if (--p->f6 == 0) delete p;
        }
        s->f240 = 0;
    }
}
