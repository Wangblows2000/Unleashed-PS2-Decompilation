#include "common.h"
extern "C" const int D_00815CA0[];
class CC_001010E0 { public: char pad0[0x18]; virtual ~CC_001010E0(); CC_001010E0(); };
class NepsTexture : public CC_001010E0 {
public:
    int f1C;
    NepsTexture();
    virtual ~NepsTexture();
};
NepsTexture::NepsTexture() : f1C(D_00815CA0[0]) {}
