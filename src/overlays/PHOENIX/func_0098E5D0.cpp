#include "common.h"
struct BaseP { u8 unk0[0x1C]; };
struct O : BaseP {
    virtual void v0();  virtual void v1();  virtual void v2();  virtual void v3();
    virtual void v4();  virtual void v5();  virtual void v6();  virtual void v7();
    virtual void v8();  virtual void v9();  virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(s32 a, s32 b, s32 c, f32 d);
    u8 unk20[0x1104 - 0x20]; s32 u1104; s32 u1108;
};
extern "C" void func_0098E5D0(O* s, s32 a, s32 b, s32 c, f32 d) {
    s->u1104 = 0; s->u1108 = 0;
    s->v26(a, b, c, d);
}
