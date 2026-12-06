#include "common.h"
extern "C" void* func_000D6BD0(unsigned int n);
class CC_StaticGimRing {
public:
    char pad[0xFFB0];
    CC_StaticGimRing();
    void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
extern "C" s32 D_0087366C;
extern "C" CC_StaticGimRing* D_00873668;
extern "C" void func_0041C020() {
    D_0087366C++;
    if (D_00873668 == 0) {
        D_00873668 = new CC_StaticGimRing;
    }
}
