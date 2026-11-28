#include "common.h"
extern char D_00405780[];
extern "C" void func_00539630(void*, void*);
struct H15Obj405720 {
    char pad[0x10];
    s32 f10;
    s32 f14;
};
extern "C" void func_00405720(H15Obj405720* a0) {
    a0->f10 = 0;
    if (a0->f14 != 0) {
        func_00539630((void*)a0->f14, D_00405780);
        a0->f14 = 0;
    }
}
