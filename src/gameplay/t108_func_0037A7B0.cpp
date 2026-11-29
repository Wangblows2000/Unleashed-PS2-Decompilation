#include "common.h"
extern "C" char D_0087C600[];
extern "C" char D_00890C80[];
extern "C" void* D_00873234;
extern "C" s8 D_00872CEC;
extern "C" void func_002AF3C0(void*);
extern "C" void func_002AF400();
extern "C" void func_00539F80(void*, void (*)(), void*);
inline void* getS() {
    if (!D_00873234) {
        if (!D_00872CEC) {
            func_002AF3C0(D_0087C600);
            func_00539F80(D_0087C600, func_002AF400, D_00890C80);
            D_00872CEC = 1;
        }
        D_00873234 = D_0087C600;
    }
    return D_00873234;
}
extern "C" void func_001F9760(void*, const void*);
class C_0084A2C0 { public: f32 x, y, z;
    C_0084A2C0(const void* p) { func_001F9760(this, p); }
    virtual ~C_0084A2C0() {} };
struct M64 { f32 m[16]; M64(); M64(const M64&); };
extern "C" char* D_00872F48;
extern "C" M64 func_001FA410(const C_0084A2C0&);
extern "C" int func_002AF780(void*, int, const M64*, int, int);
extern "C" void func_002AFA30(void*, int, const M64*);
extern "C" void func_002AFC50(void*, int);
extern "C" void func_0037A7B0(char* self) {
    if (*(int*)(self + 0x5C) == 1 && *(f32*)(self + 0x68) < 3.0f) {
        C_0084A2C0 o(D_00872F48 + 0xF0);
        M64 m = func_001FA410(o);
        if (*(int*)(self + 0x78) == -1) {
            *(int*)(self + 0x78) = func_002AF780(getS(), 0x5D, &m, 0, 1);
        } else {
            func_002AFA30(getS(), *(int*)(self + 0x78), &m);
        }
    } else if (*(int*)(self + 0x78) != -1) {
        func_002AFC50(getS(), *(int*)(self + 0x78));
        *(int*)(self + 0x78) = -1;
    }
}
