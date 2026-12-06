#include "common.h"
struct W { u32 d[4]; };
struct S5 { u32 d[1]; int f4; u32 e[6]; };
extern S5 D_00877240;
extern W D_0087C230;
extern S5* D_00873C08;
extern s8 D_00872C60;
extern "C" u8 D_00815CA0[];
extern "C" void CTextureSwap_Construct(S5*);
extern "C" void CTextureSwap_Destruct();
extern "C" void func_00539F80(S5*, void (*)(), W*);
extern "C" S5* func_005096A0(S5*, int*);
extern "C" void func_005095F0(S5*, int*);
extern "C" void func_00504790(int);
extern "C" void func_000D6700(void*);
extern "C" void func_000D6BF0(void*);
inline S5* getS() {
    if (!D_00873C08) {
        if (!D_00872C60) {
            CTextureSwap_Construct(&D_00877240);
            func_00539F80(&D_00877240, CTextureSwap_Destruct, &D_0087C230);
            D_00872C60 = 1;
        }
        D_00873C08 = &D_00877240;
    }
    return D_00873C08;
}
class CD_NeParticle_Texture { public: char pad0[0xC]; void* f0C; char pad1[8]; virtual ~CD_NeParticle_Texture(); };
class NepsTexture : public CD_NeParticle_Texture {
public:
    int f1C;
    virtual ~NepsTexture();
    void operator delete(void* p) { func_000D6BF0(p); }
};
NepsTexture::~NepsTexture() {
    void* p = f0C;
    if (p) {
        if (p) {
            func_000D6700(p);
            f0C = 0;
        }
    }
    if (f1C != *(int*)D_00815CA0) {
        func_00504790(func_005096A0(getS(), &f1C)->f4);
        func_005095F0(getS(), &f1C);
    }
}
