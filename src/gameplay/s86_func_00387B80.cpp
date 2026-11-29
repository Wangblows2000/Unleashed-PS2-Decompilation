#include "common.h"
extern "C" void func_002AF3C0(void*);
extern "C" void func_00539F80(void*, void*, void*);
extern "C" int func_002AF780(void*, int, int, int, int);
extern "C" void func_002AF400();
extern char D_0087C600[];
extern char D_00890D30[];
extern char D_00872CEC;
extern void* D_00873234;
class UnkVirt_00387B80 { public:
    char p[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual int v16();
    char pad2[8]; unsigned char b28; char pad3[3]; int f2c; int f30;
};
extern "C" void func_00387B80(UnkVirt_00387B80* o) {
    if (o->b28) o->v12();
    o->b28 = 1;
    o->f30 = o->v16();
    if (D_00873234 == 0) {
        if (D_00872CEC == 0) {
            func_002AF3C0(D_0087C600);
            func_00539F80(D_0087C600, (void*)func_002AF400, D_00890D30);
            D_00872CEC = 1;
        }
        D_00873234 = D_0087C600;
    }
    o->f2c = func_002AF780(D_00873234, o->f30, 0, 0, 0);
}
