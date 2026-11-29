#include "common.h"
extern "C" int func_00278A50(void*);
extern "C" void func_0037E400(void*, void*);
extern "C" char D_007ECEA8[];
extern "C" int func_003800A0(char* s, char* p) {
    if (*(int*)(s + 0xA34) != 0 || !func_00278A50(s)) return 0;
    if (*(int*)(p + 0x10) != 1) return 1;
    *(int*)(s + 0xB20) = *(int*)(p + 0x10);
    func_0037E400(s, D_007ECEA8);
    return 1;
}
