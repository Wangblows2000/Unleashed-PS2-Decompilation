#include "common.h"
class C_0084A2C0 {
public:
    f32 x, y, z;
    virtual ~C_0084A2C0() {}
};
struct Chain { u32 d[4]; };
struct E { char pad[0x50]; };
struct R { char pad[4]; E* arr; };
struct Mgr { u32 d[4]; };
extern Mgr D_00877240;
extern Chain D_008979C0;
extern Mgr* D_00873C08;
extern s8 D_00872C60;
extern "C" {
extern s32 D_00815CA0[];
void CTextureSwap_Construct(Mgr*);
void CTextureSwap_Destruct();
void func_00539F80(void* m, void (*d)(), Chain* b);
R* func_005096A0(Mgr*, s32*);
void func_00504790(E*);
void func_005095F0(Mgr*, s32*);
void func_000D6700(void*);
}
inline void init() {
    if (!D_00872C60) {
        CTextureSwap_Construct(&D_00877240);
        func_00539F80(&D_00877240, CTextureSwap_Destruct, &D_008979C0);
        D_00872C60 = 1;
    }
    Mgr* o = &D_00877240;
    D_00873C08 = o;
}
inline Mgr* inst() {
    if (!D_00873C08) init();
    return D_00873C08;
}
class UnkDtor_0043A480 {
public:
    s32 w0;
    void* w4;
    s32 w8;
    s32 wC;
    C_0084A2C0 m10;
    ~UnkDtor_0043A480();
};
UnkDtor_0043A480::~UnkDtor_0043A480() {
    if (w8 != D_00815CA0[0]) {
        R* r = func_005096A0(inst(), &w8);
        for (s32 i = 0; i < 8; i++) func_00504790(&r->arr[i]);
        func_005095F0(inst(), &w8);
        w8 = D_00815CA0[0];
    }
    if (w4) {
        func_000D6700(w4);
        w4 = 0;
    }
    w0 = 0;
}
