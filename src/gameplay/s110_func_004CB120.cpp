#include "common.h"
class UnkVirt_004CB120 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
};
extern "C" f32 D_00873934;
extern "C" UnkVirt_004CB120* func_00164070();
extern "C" void func_0049E3D0(void*);
extern "C" void func_0049F9F0(void*);
extern "C" void func_0020A520(void*);
extern "C" void func_00185AB0(void*, f32);
extern "C" void func_004A04D0(void*);
extern "C" void func_0020A4C0(void*, int);
extern "C" s32 func_00167510(void*, void*, void*, int);
extern "C" f32 func_00167660(s32);
extern "C" void func_0020A4B0(void*, f32);
extern "C" void func_0016E2C0(void*, int);
extern "C" void func_001856E0(void*, int);
extern "C" void func_001856D0(void*, int);
extern "C" void func_004CB120(void* self) {
    UnkVirt_004CB120* h = func_00164070();
    func_0049E3D0(h);
    if (*(u8*)((char*)h + 0x1418)) func_0049F9F0(h);
    if (*(u8*)((char*)h + 0x12C1) == 0) {
        func_0020A520(self);
    } else {
        func_00185AB0(h, -1.0f);
        func_004A04D0(h);
        func_0020A4C0(self, 0);
        s32 a;
        f32 b;
        f32 t;
        if (func_00167510(*(void**)((char*)h + 0x114), &a, &b, 0x2E)) {
            t = b * func_00167660(a);
        } else {
            t = D_00873934;
        }
        func_0020A4B0(self, t);
        func_0016E2C0(h, 0xD5);
        func_001856E0(h, 0x1A);
        func_001856D0(h, 0x13);
        h->v25();
    }
}
