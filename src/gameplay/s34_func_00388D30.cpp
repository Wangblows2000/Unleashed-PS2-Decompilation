#include "common.h"
extern "C" void* func_000D6BD0(u32 n);
extern "C" void* CLCubeMovable_Construct(void* p);
extern "C" void* CLCubeDefault_Construct(void* p);
extern "C" void* func_00388D30(void** t, s32 k, s32 f) {
    t[1] = 0;
    if (f) k = 2;
    *(s32*)t = k;
    switch (k) {
    case 0: {
        void* p = func_000D6BD0(0x194);
        if (p) p = CLCubeMovable_Construct(p);
        t[1] = p;
        break;
    }
    case 1:
    case 2: {
        void* p = func_000D6BD0(4);
        if (p) p = CLCubeDefault_Construct(p);
        t[1] = p;
        break;
    }
    }
    return t;
}
