#include "common.h"
struct O { u8 pad[0x96]; u8 st; };
extern "C" s32 func_005104D0(O* o);
extern "C" void* func_000FE460();
extern "C" void* func_0047D8A0();
extern "C" s32 func_0047DAA0(void* p);
extern "C" void func_000FE480(void* p, s8 v);
extern "C" s32 func_000FE490(void* p);
extern "C" void func_0050B490(O* o);
static inline void Inner(O* o) {
    switch (o->st) {
    case 0: {
        void* a = func_000FE460();
        func_000FE480(a, func_0047DAA0(func_0047D8A0()));
        o->st++;
        break;
    }
    case 1:
        if (func_000FE490(func_000FE460())) o->st++;
        break;
    case 2:
        func_0050B490(o);
        break;
    }
}
extern "C" void func_0050E560(O* o) {
    switch (o->st) {
    case 0:
        o->st++;
        break;
    case 1:
        if (!(u8)func_005104D0(o)) o->st++;
        break;
    case 2:
        Inner(o);
        break;
    }
}
