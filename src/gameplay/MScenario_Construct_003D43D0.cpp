#include "common.h"
extern "C" u8 D_00857150[];
extern void* D_00873548;
extern int D_0087275C;
extern "C" void func_000D85D0(void* p);
extern "C" void* MScenario_Construct(char* s) {
    func_000D85D0(s);
    *(void**)s = D_00857150;
    *(int*)(s + 4) = 0;
    if (D_00873548 == 0) D_00873548 = s;
    *(int*)(s + 0xC) = 0;
    *(int*)(s + 0x8) = 0;
    *(int*)(s + 0x10) = 0xF;
    D_0087275C = 0;
    return s;
}
/* MScenario_Construct was func_003D43D0 (address 0x003D43D0); evidence: analysis/naming/names.csv */
