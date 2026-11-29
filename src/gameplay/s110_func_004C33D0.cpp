#include "common.h"
class B0 { public: virtual ~B0() {} };
class Rf : public B0 { public: u16 f; s16 c; };
extern "C" void func_00109270(void*);
extern "C" void func_00108F90(void*);
inline void rel(Rf*& p) {
    Rf* q = p;
    if (q) {
        if (q->f) {
            if (--q->c == 0) delete q;
        }
        p = 0;
    }
}
extern "C" void func_004C33D0(char* self) {
    func_00109270(self);
    func_00108F90(self);
    rel(*(Rf**)(self + 0x290));
    rel(*(Rf**)(self + 0x28C));
}
