#include "common.h"
struct COB { void* a; u32 b; void* c; };
class CO_000DCC90_000D2760 : public COB { public: CO_000DCC90_000D2760(const char* s); ~CO_000DCC90_000D2760(); };
struct It { char* p; };
extern "C" It func_002350C0(void* m, const COB& k);
extern "C" s32 func_00234FC0(char* self, const char* key) {
    It it;
    it = func_002350C0(self, CO_000DCC90_000D2760(key));
    if (it.p == self + 4) return -1;
    return *(s32*)(it.p + 0x18);
}
