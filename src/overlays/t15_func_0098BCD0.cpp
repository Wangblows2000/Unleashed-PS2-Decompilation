#include "common.h"
struct CVector_MORAY {
    f32 x, y, z;
    CVector_MORAY(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {}
    virtual ~CVector_MORAY() {}
};
struct CC_002F3800 { s32 w; CC_002F3800(void*, s32); };
extern "C" void* func_000D6BD0(unsigned int);
struct CC_0099FE60 {
    u8 pad[0x600];
    CC_0099FE60(s32, f32, const CVector_MORAY&);
    void* operator new(unsigned int n) { return func_000D6BD0(n); }
};
class UnkVirt_0098BCD0 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(s32, f32, s32, s32);
};
class S : public UnkVirt_0098BCD0 {
public:
    u8 p20[0xBEC - 0x20]; s32 wBEC; u8 pBF0[0xCEC - 0xBF0]; u8 uCEC[4];
};
extern "C" s32 func_002F37E0(void*);
extern "C" s32 func_0098D780(S*, s32, s32, s32);
extern "C" void func_0098BCD0(S* s) {
    s->v26(0xC, 0.2f, 0, 0);
    CC_002F3800 h(s->uCEC, 0);
    new CC_0099FE60(func_002F37E0(s->uCEC), 120.0f, CVector_MORAY(0.0f, 7.6f, 0.0f));
    func_0098D780(s, 0x1B1FAE, 0, -1);
    s->wBEC = 1;
}
