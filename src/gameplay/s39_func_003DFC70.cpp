#include "common.h"
struct O { char p0[0x90C]; int f90C; };
extern "C" void func_003E1590(O*);
extern "C" void func_003DFC70(O* s, int k) {
    switch (k) {
    case 0: s->f90C = 0; break;
    case 2: s->f90C = 3; break;
    case 4: s->f90C = 5; break;
    case 5: s->f90C = 6; break;
    case 3: s->f90C = 4; break;
    case 1: s->f90C = 2; break;
    case 6: s->f90C = 7; break;
    default:
    case 7: s->f90C = 1; break;
    }
    func_003E1590(s);
}
