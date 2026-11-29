#include "common.h"
extern "C" int func_001856C0(void* self, int n);
extern "C" void func_001F9760(void* d, void* s);
class C_0084A2C0 {
public:
    f32 x, y, z;
    C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, (void*)&o); }
    virtual ~C_0084A2C0() {}
};
extern "C" C_0084A2C0 func_001E72A0(char* self, const C_0084A2C0& d) {
    if (func_001856C0(self, 0x30)) {
        char* q = self + 0x1130;
        if (*(int*)(self + 0x1144) == 1) {
            switch (*(int*)(q + 0x18)) {
            case 3: return C_0084A2C0(0.0f, 0.0f, 1.0f);
            case 4: return C_0084A2C0(0.0f, 0.0f, -1.0f);
            case 1: return C_0084A2C0(-1.0f, 0.0f, 0.0f);
            case 2: return C_0084A2C0(1.0f, 0.0f, 0.0f);
            }
        }
    }
    return d;
}
