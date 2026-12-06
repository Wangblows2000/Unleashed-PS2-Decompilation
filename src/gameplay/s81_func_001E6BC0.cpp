#include "common.h"
extern "C" void func_001F94C0(void* p);
class CVector { public: char pad[0xC]; CVector() { func_001F94C0(this); } virtual ~CVector() {} };
extern "C" int func_001856C0(void* self, int n);
extern "C" void func_00185730(void* self, int a, int b);
extern "C" CVector func_001F9310(const CVector& a, const CVector& b);
extern "C" CVector func_000DB420(int a, const CVector& b);
extern "C" int func_001E6A60(void* self, CVector* a, CVector* b, CVector* c, f32* o1, f32* o2);
extern "C" void func_001E6BC0(char* self, int a, int b) {
    if (func_001856C0(self, 0x30)) {
        if (*(int*)(self + 0x1144) == 0) {
            func_00185730(self, a, b);
            return;
        }
        CVector v1;
        CVector v2;
        CVector v3;
        f32 f1, f2;
        if (func_001E6A60(self, &v1, &v2, &v3, &f1, &f2)) {
            func_000DB420(a, func_001F9310(v3, v2));
            func_000DB420(b, v3);
            return;
        }
    }
    func_00185730(self, a, b);
}
