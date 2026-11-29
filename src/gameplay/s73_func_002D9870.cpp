#include "common.h"
extern "C" void* func_002D6230(s32 a);
extern "C" void func_001EF2E0(void* p, s32 a);
extern "C" void func_002AF3C0(void* p);
extern "C" void func_002AF400();
extern "C" void func_00539F80(void* p, void* f, void* g);
extern "C" void func_002AF780(void* inst, s32 a, void* buf, s32 z, s32 o);
extern "C" char D_0087C600[];
extern "C" void* D_00873234;
extern "C" s8 D_00872CEC;
struct Loc { char b[0x40]; };
struct Q { char pad[0xD0]; s32 d0; };
extern "C" char D_00885B60[];
class B9870 { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
 virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
 virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
 virtual s32 v16(); char pad2[0x14]; s32 w20; };
extern "C" void func_002D9870(B9870* t) {
    Loc l;
    func_001EF2E0(&l, ((Q*)func_002D6230(*(s32*)((char*)t + 0x20)))->d0);
    if (D_00873234 == 0) {
        if (D_00872CEC == 0) {
            func_002AF3C0(D_0087C600);
            func_00539F80(D_0087C600, (void*)func_002AF400, D_00885B60);
            D_00872CEC = 1;
        }
        D_00873234 = D_0087C600;
    }
    void* g = D_00873234;
    func_002AF780(g, t->v16(), &l, 0, 1);
}
