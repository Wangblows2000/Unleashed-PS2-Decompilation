#include "common.h"
extern "C" char D_0087C600[];
extern "C" char D_00890CF0[];
extern "C" void* D_00873234;
extern "C" s8 D_00872CEC;
extern "C" void func_002AF3C0(void*);
extern "C" void func_002AF400();
extern "C" void func_00539F80(void*, void (*)(), void*);
inline void* getS() {
    if (!D_00873234) {
        if (!D_00872CEC) {
            func_002AF3C0(D_0087C600);
            func_00539F80(D_0087C600, func_002AF400, D_00890CF0);
            D_00872CEC = 1;
        }
        D_00873234 = D_0087C600;
    }
    return D_00873234;
}
class CVector { public: f32 x, y, z; CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~CVector() {} };
struct R16 { char b[0x40]; };
extern "C" char* func_002D6230(int);
extern "C" void func_001EF2E0(R16*, int);
extern "C" CVector func_001FA620(const R16&, const CVector&);
extern "C" CVector func_0016DE60(void*);
extern "C" CVector func_000ED300(const CVector&, const CVector&);
extern "C" void func_001F9D70(R16*, const CVector&);
extern "C" void func_002AFA30(void*, int, void*);
extern "C" void func_003873A0(char* t) {
    if (*(int*)(t + 0x28) != -1) {
        char* p = func_002D6230(*(int*)(t + 0x20));
        R16 q;
        func_001EF2E0(&q, *(int*)(p + 0xD0));
        CVector a = func_001FA620(q, CVector(0.0f, 0.5f, 0.0f));
        func_001F9D70(&q, func_000ED300(func_0016DE60(p), a));
        func_002AFA30(getS(), *(int*)(t + 0x28), &q);
    }
}
