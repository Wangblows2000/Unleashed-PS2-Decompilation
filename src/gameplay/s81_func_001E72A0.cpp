#include "common.h"
extern "C" int func_001856C0(void* self, int n);
extern "C" void func_001F9760(void* d, void* s);
class CVector {
public:
    f32 x, y, z;
    CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    CVector(const CVector& o) { func_001F9760(this, (void*)&o); }
    virtual ~CVector() {}
};
extern "C" CVector func_001E72A0(char* self, const CVector& d) {
    if (func_001856C0(self, 0x30)) {
        char* q = self + 0x1130;
        if (*(int*)(self + 0x1144) == 1) {
            switch (*(int*)(q + 0x18)) {
            case 3: return CVector(0.0f, 0.0f, 1.0f);
            case 4: return CVector(0.0f, 0.0f, -1.0f);
            case 1: return CVector(-1.0f, 0.0f, 0.0f);
            case 2: return CVector(1.0f, 0.0f, 0.0f);
            }
        }
    }
    return d;
}
