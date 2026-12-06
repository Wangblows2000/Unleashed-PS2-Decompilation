#include "common.h"
struct W19B { u32 d[4]; };
struct S509 { u32 d[8]; };
struct Cp { u32 d[16]; };
extern "C" u8 D_00859C50[];
extern "C" u8 D_00859C80[];
extern S509 D_00877120;
extern W19B D_00897D30;
extern S509* D_00872CD8;
extern s8 D_00872C48;
extern "C" void TMainTask_Construct(S509*);
extern "C" void func_000E4CE0();
extern "C" void func_00539F80(S509* m, void (*d)(), W19B* b);
extern "C" int func_000E5540(S509*, int);
extern "C" void func_00108940(void*, int, int);
extern "C" void func_003D7AB0();
extern "C" void func_003D7AE0();
extern "C" void __construct_array(void* p, void (*a)(), void (*b)(), s32 c, s32 d);
extern "C" void func_000DA100();
extern "C" void func_000DA130();
extern "C" void func_003D7E60(void*);
extern "C" void func_0045E680(void*);
extern "C" void func_0045E810(void*);
extern "C" void func_0045EA10(void*);
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_001F9D00(void*);
extern "C" void func_001F80F0(void*, const C_0084A2C0&);
class C_00859C50 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18();
    virtual void v19(s32, s32);
};
extern "C" void* func_0045E370(char* t, char* s) {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(&D_00877120);
            func_00539F80(&D_00877120, func_000E4CE0, &D_00897D30);
            D_00872C48 = 1;
        }
        D_00872CD8 = &D_00877120;
    }
    func_00108940(t, (int)s, func_000E5540(D_00872CD8, 8));
    *(void**)(t + 0x1C) = D_00859C50;
    *(void**)(t + 0x48) = D_00859C80;
    *(u8*)(t + 0x170) = 0;
    *(Cp*)(t + 0x174) = *(Cp*)s;
    __construct_array(t + 0x1B4, func_003D7AB0, func_003D7AE0, 0x20, 2);
    __construct_array(t + 0x1F4, func_000DA100, func_000DA130, 0x18, 2);
    func_003D7E60(t + 0x224);
    *(u8*)(t + 0x254) = 0;
    *(u8*)(t + 0x255) = 0;
    func_0045E680(t);
    func_0045E810(t);
    func_0045EA10(t);
    func_001F80F0(t, func_001F9D00(t + 0xC0));
    ((C_00859C50*)t)->v19(2, 2000);
    return t;
}
