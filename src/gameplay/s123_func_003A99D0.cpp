#include "common.h"
extern "C" char D_007F0780[];
extern "C" char D_007EFED8[];
extern "C" char D_007EFEE8[];
extern "C" char D_007EFED0[];
extern "C" int func_00217A50(void* a, void* b);
extern "C" int func_002173B0(void* a, void* b);
extern "C" int func_00217530(void* a, void* b, void* c);
extern "C" void func_002178B0(void* a, void* b);
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
struct BsA { BsA(void* s, void* b) { func_002194A0(this, s, D_007F0780, b, 1); } };
class C_00850390 : public BsA { public: C_00850390(void* s, void* b) : BsA(s, b) {} virtual void v0(); char pad[0x4]; };
extern "C" void func_003A99D0(char* self) {
    if (!func_00217A50(self + 0x854, D_007F0780)) {
        if (func_002173B0(self + 0x854, D_007F0780)) {
            if (func_00217530(self + 0x854, D_007F0780, D_007EFED8)) {
                C_00850390 a(self + 0x854, D_007EFEE8);
                CSDLIB_RCPtrAbs_Construct2(&a, 0);
            } else if (func_00217530(self + 0x854, D_007F0780, D_007EFEE8)) {
                C_00850390 b(self + 0x854, D_007EFED0);
                CSDLIB_RCPtrAbs_Construct2(&b, 0);
            } else {
                func_002178B0(self + 0x854, D_007F0780);
            }
        }
    }
}
