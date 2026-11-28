#include "common.h"
struct H15Obj406020 {
    s32 w[4];
    s32 f10;
};
extern "C" void func_002F37A0(void*);
extern "C" H15Obj406020* func_00406020(H15Obj406020* a0) {
    char* p = (char*)a0;
    do {
        func_002F37A0(p);
        p += 4;
    } while (p < (char*)a0 + 0x10);
    a0->f10 = 0;
    return a0;
}
