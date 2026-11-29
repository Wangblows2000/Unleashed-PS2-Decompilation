#include "common.h"
extern "C" int func_00182E50(void* a);
extern "C" int func_001856C0(void* a, int b);
extern "C" int func_001E2330(void* a, void* b);
extern "C" int func_001DB3D0(void* a, void* b, int c);
extern "C" int func_001E0640(void* a, void* b);
extern "C" int func_001DFE40(void* self, void* a1) {
    if (func_00182E50(self)) return 0;
    if (!func_001856C0(self, 7)) {
        if (func_001E2330(self, a1)) return 1;
        if (func_001DB3D0(self, a1, 0)) return 1;
        if (func_001E0640(self, a1)) return 1;
    }
    return 0;
}
