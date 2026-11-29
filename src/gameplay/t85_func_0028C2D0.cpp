#include "common.h"
// Applies a render state block (TENTATIVE): optional texture binding through func_0028C810() singleton,
// func_0028C620(a, o), then enables/disables a mode and issues virtual slot 5 or 8 on func_0027F570()
// with (o->+0x90, 4, o+0x58, 3).
class UnkVirt_0028C2D0 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5(s32 a, s32 b, void* c, s32 d);
    virtual void v6();
    virtual void v7();
    virtual void v8(s32 a, s32 b, void* c, s32 d);
};
extern "C" UnkVirt_0028C2D0* func_0027F570(void);
extern "C" void* func_0028C810(void);
extern "C" void func_0028C8E0(void* a, void* b, s32 c);
extern "C" void func_0028C620(void* a, void* o);
extern "C" void func_0028CC00(void* a, s32 f);
extern "C" void func_0028CA20(void* a);
extern "C" void func_0028C2D0(void* self, void* a, void* b, char* o) {
    s32* p = *(s32**)(o + 0x94);
    char* m = o + 0x58;
    if (p) func_0028C8E0(func_0028C810(), b, *p);
    func_0028C620(a, o);
    if (*(void**)(o + 0x94)) {
        func_0028CC00(func_0028C810(), 1);
        func_0028CA20(func_0028C810());
        func_0027F570()->v5(*(s32*)(o + 0x90), 4, m, 3);
    } else {
        func_0028CC00(func_0028C810(), 0);
        func_0028CA20(func_0028C810());
        func_0027F570()->v8(*(s32*)(o + 0x90), 4, m, 3);
    }
}
