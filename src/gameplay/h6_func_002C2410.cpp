#include "common.h"
class H7Vtbl {
public:
    char pad[8];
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
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31(s32 a);
};
extern "C" void func_002C1CF0(u8* self, s32 a1);
extern "C" void func_002C2470(u8* self);
extern "C" void func_002C2410(u8* self, s32 a1) {
    func_002C1CF0(self, a1);
    func_002C2470(self);
    H7Vtbl* o1 = *(H7Vtbl**)(self + 0x1A4);
    o1->v31(a1);
    H7Vtbl* o2 = *(H7Vtbl**)(self + 0x1A0);
    o2->v31(a1);
}
