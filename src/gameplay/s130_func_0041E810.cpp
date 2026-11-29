#include "common.h"
extern "C" void func_000D6BF0(void*);
extern "C" void func_000FAF80(void*);
extern "C" char D_008922B0[];
struct Hn { char pad[4]; u16 fl; };
extern "C" s32 D_0087366C;
extern "C" Hn* D_00873668;
extern "C" s32 D_00873674;
extern "C" s8 D_00873670;
struct UnkP_0041E810 {
    u8 unk0[0x1C];
    virtual ~UnkP_0041E810();
    virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5();
    virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10();
    virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20();
    virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25();
    virtual void v26(); virtual void v27(); virtual void v28();
    u8 unk1[0x28];
};
struct CD_001089E0 : UnkP_0041E810 { void* q48; virtual ~CD_001089E0(); };
extern "C" u8 D_00858890[];
extern "C" u8 D_008589B0[];
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
class C_00858980 : public CD_001089E0 {
public:
    char pad2[0x170 - 0x4C];
    u8 f170; char pad4[3];
    virtual ~C_00858980() {
        q48 = D_008589B0;
        v28();
        v26();
        D_0087366C--;
        if (D_00873668 && D_0087366C == 0) { D_00873668->fl |= 1; D_00873668 = 0; }
        if (f170) {
            if (D_00873674 > 0) { if (--D_00873674 == 0) { func_000FAF80(D_008922B0); D_00873670 = 0; } f170 = 0; }
        }
    }
};
class C_00858860 : public C_00858980 {
public:
    char pad3[0x1B0 - 0x174];
    C_0084A2C0 m1B0;
    virtual ~C_00858860();
    void operator delete(void* p) { func_000D6BF0(p); }
};
C_00858860::~C_00858860() {
    q48 = D_00858890;
    v26();
}
