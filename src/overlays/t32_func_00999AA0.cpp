#include "common.h"
class B { public: char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6();
    virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13();
    virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20();
    virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual s32 v28(); };
struct O : public B {
    u8 p0[0x9B8 - 0x20]; s32 u9B8; u8 p1[0xA04 - 0x9BC]; s32 uA04; s32 uA08;
    void func_009966E0(); void func_00996A20(); void func_00996B00(); void func_00997B10(); void func_00996D10(); void func_00997080(); void func_00997C20(); void func_00997FB0(); void func_00998310(); void func_00998800(); void func_00998330(); void func_00998DB0(); void func_00999A40(); void func_00999DB0(); void func_0099A0C0(); void func_0099A880(); void func_0099AA20(); void func_0099AAB0();
};
typedef void (O::*PM)();

extern "C" void func_00999AA0(O* s) {
    if (s->v28()) {
    PM tab[18] = { &O::func_009966E0, &O::func_00996A20, &O::func_00996B00, &O::func_00997B10, &O::func_00996D10, &O::func_00997080, &O::func_00997C20, &O::func_00997FB0, &O::func_00998310, &O::func_00998800, &O::func_00998330, &O::func_00998DB0, &O::func_00999A40, &O::func_00999DB0, &O::func_0099A0C0, &O::func_0099A880, &O::func_0099AA20, &O::func_0099AAB0 };
        s->uA08 = s->uA04;
        s->uA04 = 7;
        s->u9B8 = 0;
        (s->*tab[s->uA04])();
    }
}
