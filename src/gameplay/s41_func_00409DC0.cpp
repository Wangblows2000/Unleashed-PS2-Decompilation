#include "common.h"
class Rc { public: virtual ~Rc(); u16 a; s16 cnt; };
struct S { char pad[0x20C]; Rc* r; };
extern "C" void func_00109270(void* s);
extern "C" void func_00108F90(void* s);
extern "C" void func_00409DC0(S* s) {
    func_00109270(s);
    Rc* r = s->r;
    if (r) {
        if (r->a) {
            r->cnt--;
            if (r->cnt == 0) {
                delete r;
            }
        }
        s->r = 0;
    }
    func_00108F90(s);
}
