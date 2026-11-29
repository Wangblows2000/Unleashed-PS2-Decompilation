#include "common.h"
extern "C" char D_0087C600[];
extern "C" char D_00890CF0[];
extern "C" void* D_00873234;
extern "C" s8 D_00872CEC;
extern "C" void func_002AF3C0(void*);
extern "C" void func_002AF400();
extern "C" void func_00539F80(void*, void (*)(), void*);
extern "C" s32 func_002AF780(void*, int, void*, int, int);
extern "C" void func_002AFB80(void*, int, int, int);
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
class UnkVirt_003871E0 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12();
    char pad2[0x28 - 0x20];
    int h;
};
extern "C" void func_003871E0(UnkVirt_003871E0* t) {
    if (t->h != -1) t->v12();
    t->h = func_002AF780(getS(), 8, 0, 0, 0);
    func_002AFB80(getS(), t->h, 0, 1);
}
