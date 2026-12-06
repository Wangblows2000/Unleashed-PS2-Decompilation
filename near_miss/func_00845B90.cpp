// near miss: 5/19 with -Cpp_exceptions on, original stores use $at (not MW C)
#include "common.h"
struct G00845B90 {
    void* vt;
    s16 a;
    s16 b;
    char pad[8];
};
extern "C" u8 D_00860A20[];
extern "C" G00845B90 D_008A4B78;
extern "C" u8 D_008A4B68[];
extern "C" void func_005CFF90(void* p, s32 f);
extern "C" void func_00539F80(void* obj, void* dtor, void* chain);
extern "C" void func_00845B90(void) {
    D_008A4B78.b = 1;
    D_008A4B78.vt = D_00860A20;
    func_00539F80(&D_008A4B78, (void*)func_005CFF90, D_008A4B68);
}
