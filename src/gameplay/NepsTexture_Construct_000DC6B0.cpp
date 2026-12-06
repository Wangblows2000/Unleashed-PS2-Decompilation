#include "common.h"
extern "C" const int D_00815CA0[];
class CC_NeParticle_Texture { public: char pad0[0x18]; virtual ~CC_NeParticle_Texture(); CC_NeParticle_Texture(); };
class NepsTexture : public CC_NeParticle_Texture {
public:
    int f1C;
    NepsTexture();
    virtual ~NepsTexture();
};
NepsTexture::NepsTexture() : f1C(D_00815CA0[0]) {}
