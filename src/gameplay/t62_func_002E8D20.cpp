#include "common.h"
#define V(n) virtual void v##n();
class UnkVirt_002E8D20 {
public:
    V(0) V(1) V(2) V(3) V(4) V(5) V(6) V(7) V(8) V(9)
    V(10) V(11) V(12) V(13) V(14) V(15) V(16) V(17) V(18) V(19)
    V(20) V(21) V(22) V(23) V(24) V(25) V(26)
    virtual s32 v27();
};
struct T62S002E8D20 { char pad[0x20]; void* p20; };
extern "C" UnkVirt_002E8D20* func_002D6230(void* p);
extern "C" s32 func_002E8D20(T62S002E8D20* s) {
    UnkVirt_002E8D20* o = func_002D6230(s->p20);
    s32 r = 0x1B;
    switch (o->v27()) {
    case 1: r = 0x1B; break;
    case 2: r = 0x1C; break;
    case 3: r = 0x1D; break;
    case 4: r = 0x1E; break;
    case 5: r = 0x1F; break;
    case 6: r = 0x1F; break;
    case 7: r = 0x1F; break;
    case 8: r = 0x1F; break;
    }
    return r;
}
