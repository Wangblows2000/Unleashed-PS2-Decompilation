#include "common.h"
extern "C" char D_007FE180[];
extern "C" s32 func_00119AD0(void* p);
extern "C" int func_0011AB80(void* p, const char* s);
extern "C" s32 func_002A2720(void* p, s32 n);
extern "C" void* func_00224C90(void* p, s32 n);
extern "C" void* func_002E2A80(void* v);
extern "C" void func_0043B1C0(void* a, void* b);
struct Z {};
inline bool get(void* p, void*& v, Z) {
    if (func_002A2720(p, 2)) {
        v = func_00224C90(p, 2);
        return true;
    }
    return false;
}
extern "C" int func_0047CFC0(u8* self, void* p) {
    if (func_00119AD0(p) != 2) return func_0011AB80(p, D_007FE180);
    void* v;
    if (!get(p, v, Z())) return func_0011AB80(p, D_007FE180);
    func_0043B1C0(self + 0x1B0, func_002E2A80(v));
    return 0;
}
