#include "common.h"
extern "C" void func_000D6700(void*);
extern "C" void ADXPlayer_vfunc02(char* self) {
    for (int i = 0; i < 2; i++) {
        void** p = (void**)(self + i * 20 + 0x1C);
        if (*p) {
            func_000D6700(*p);
            *p = 0;
        }
    }
}
/* ADXPlayer_vfunc02 was func_002C2A10 (address 0x002C2A10); evidence: analysis/naming/names.csv */
