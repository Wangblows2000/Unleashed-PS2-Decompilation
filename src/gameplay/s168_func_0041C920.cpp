#include "common.h"
extern "C" void* D_00872F58;
extern "C" char* func_00552A30(void* h, unsigned int n, int t);
class CC_hkpSphereShape {
public:
    char pad[0x20];
    CC_hkpSphereShape(f32 a);
    void* operator new(unsigned int n) {
        char* p = func_00552A30(D_00872F58, n, 0x26);
        *(u16*)(p + 4) = n;
        return p;
    }
};
extern "C" void func_0041C920(char* s) {
    *(CC_hkpSphereShape**)(s + 0x1D4) = new CC_hkpSphereShape(0.5f);
}
