#include "common.h"
class UnkVirt_0037DEE0 { public:
    char pad0[4]; u16 f4; char pad[0x1C - 6];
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
    virtual int v24();
};
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" s32 D_00873108;
extern "C" s32 func_00278A00(void* self);
extern "C" s32 func_00405CD0(void* p);
extern "C" s32 func_001F7B00(void* self);
extern "C" C_0084A2C0 func_0037E6F0(void* self);
extern "C" f32 func_001F94F0(void* a, const C_0084A2C0& b);
extern "C" void func_001F7C00(void* self, int a);
extern "C" void func_0023B0D0(void* self, int a);
extern "C" void func_0023B010(void* self, int a);
extern "C" C_0084A2C0 func_0025BDC0(void* a, void* b);
extern "C" void func_00278B40(void* self, void* p);
extern "C" s32 func_0037DEE0(UnkVirt_0037DEE0* self) {
    char* c = (char*)self;
    if (D_00873108) {
        self->f4 |= 1;
        return 0;
    }
    if (*(u8*)(c + 0xB0C) == 1) {
        if ((u8)func_00278A00(self) == 0) return 0;
        if (func_00405CD0(c + 0xBF0) == 0) return 0;
        *(u8*)(c + 0xB0C) = 0;
    }
    if (func_001F7B00(self) == 0) {
        bool far;
        {
            C_0084A2C0 t = func_0037E6F0(self);
            far = func_001F94F0(c + 0x520, t) >= 10.0f;
        }
        if (far) {
            func_001F7C00(self, 0);
            *(s32*)(c + 0xA20) = 0;
            func_0023B0D0(self, 0);
            func_0023B010(self, self->v24());
            func_0025BDC0(c + 0xAD0, c + 0x99C);
            func_00278B40(self, c + 0xAD0);
            return 0;
        }
    }
    func_001F7C00(self, 1);
    *(s32*)(c + 0xA20) = 1;
    func_0023B0D0(self, 1);
    return 1;
}
