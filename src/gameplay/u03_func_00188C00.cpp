#include "common.h"
struct COB { void* a; u32 b; void* c; };
class CO_000DCC90_000D2760 : public COB { public: CO_000DCC90_000D2760(const char* s); ~CO_000DCC90_000D2760(); };
extern "C" const char* D_00870B94;
extern "C" s32 func_0016DF70(void*, s32);
extern "C" void func_00183060(void*, COB*);
static inline bool doit(void* self) {
    if (func_0016DF70(self, 1) != 0) {
        CO_000DCC90_000D2760 s(D_00870B94);
        func_00183060(self, &s);
        return true;
    }
    return false;
}
extern "C" s32 func_00188C00(void* self) {
    if (doit(self)) return 1;
    return 0;
}
