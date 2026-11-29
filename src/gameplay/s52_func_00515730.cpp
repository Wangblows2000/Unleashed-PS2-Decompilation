#include "common.h"
extern "C" void func_00513780(void* t);
extern "C" void func_004BE6F0(void* t);
extern "C" void func_00515540(void* t);
extern "C" s32 func_004BF0D0(void* t);
extern "C" s32 func_005104D0(void* t);
struct O { char p[0x188]; s32 f188; };
extern "C" void func_00515730(O* t) {
    func_00513780(t);
    func_004BE6F0(t);
    switch (t->f188) {
    case 2:
        func_00515540(t);
        break;
    case 3:
        if (func_004BF0D0(t) == 0) {
            if (func_005104D0(t) == 0) t->f188 = 0;
        }
        break;
    }
}
