#include "common.h"
extern "C" void* func_000D6BD0(unsigned int n);
extern "C" void* func_00116350(int n);
extern "C" void func_0011C830(void* L, void* f);
extern "C" int func_001F58A0(void* L);
extern "C" void func_00118F20(void* L);
extern "C" void sqstd_register_iolib(void* L);
extern "C" void func_00158820(void* L);
extern "C" void sqstd_register_mathlib(void* L);
extern "C" void sqstd_register_stringlib(void* L);
extern "C" void func_00157CE0(void* L);
extern "C" void func_001F48E0(void* p, int k);
extern "C" void func_00119B60(void* L, int k);
class CC_SquirrelObject {
public:
    char pad[0xC];
    CC_SquirrelObject();
    void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
extern "C" void* D_00872F70;
extern "C" CC_SquirrelObject* D_00872F74;
extern "C" void SqVM_Initialize(void* L) {
    if (L == 0) {
        D_00872F70 = func_00116350(0x400);
        func_0011C830(D_00872F70, (void*)func_001F58A0);
        func_00118F20(D_00872F70);
        sqstd_register_iolib(D_00872F70);
        func_00158820(D_00872F70);
        sqstd_register_mathlib(D_00872F70);
        sqstd_register_stringlib(D_00872F70);
        func_00157CE0(D_00872F70);
    } else {
        D_00872F70 = L;
        func_00118F20(D_00872F70);
    }
    D_00872F74 = new CC_SquirrelObject;
    func_001F48E0(D_00872F74, -1);
    func_00119B60(D_00872F70, 1);
}
/* SqVM_Initialize was func_001F5750 (address 0x001F5750); evidence: analysis/naming/names.csv */
