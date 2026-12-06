#include "common.h"
struct Msg_00119AE0 { u32 id; int v; };
extern "C" Msg_00119AE0 D_00872DC0;
extern "C" void SQVM_Push(void*, Msg_00119AE0*);
extern "C" void func_00119B60(void*, int);
extern "C" void sq_settop(char* self, int target) {
    int d = *(int*)(self + 0x30) - *(int*)(self + 0x34);
    if (target < d) {
        func_00119B60(self, d - target);
    } else {
        while (d < target) {
            SQVM_Push(self, &D_00872DC0);
        }
    }
}
/* sq_settop was func_00119AE0 (address 0x00119AE0); evidence: analysis/naming/names.csv */
