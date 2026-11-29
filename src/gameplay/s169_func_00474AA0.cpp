#include "common.h"
extern "C" f32 D_0087082C;
class B {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(f32 f, int n, u8 b, int z);
};
class S : public B { public: char pad2[0x360 - 0x20]; s32 f360; char pad3[0x5AC - 0x364]; u32 f5AC; };
extern "C" int func_00474AA0(S* s, int n, int b) {
    u32 v = s->f5AC + n;
    s->f5AC = v;
    if (v > 2) {
        s->f5AC = 0;
        return 0;
    }
    s->v26(D_0087082C, s->f360 + n, b, 0);
    return 1;
}
