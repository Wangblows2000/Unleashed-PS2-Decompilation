#include "common.h"
class UnkVirt_00192330 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); };
extern "C" s32 func_00192450(void* a);
extern "C" void func_00178790(s32 a, s32 b, s32 c);
extern "C" void func_000DCC90(void* a, s32 b);
extern "C" void func_0016E760(void* a, void* b);
extern "C" void func_000D2760(void* a, s32 b);
extern "C" void func_0016E210(void* a, s32 b);
extern "C" void func_00192460(void* a, s32 b);
extern s32 D_00870B90;
struct V16 { char b[16]; } __attribute__((aligned(16)));
class W : public UnkVirt_00192330 { public: char p[0x37C - 4]; s32 h; char q[0x5F0 - 0x380]; u32 k; };
extern "C" void func_00192330(W* p, s32 a1) {
    if (!func_00192450(p)) {
        p->v25();
        func_00178790(p->h, 0x32, 1);
        V16 tmp;
        func_000DCC90(&tmp, D_00870B90);
        func_0016E760(p, &tmp);
        func_000D2760(&tmp, -1);
        func_00178790(p->h, 9, 1);
        func_0016E210(p, 0);
        p->k = 0xBF800000;
    }
    func_00192460(p, a1);
}
