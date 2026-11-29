#include "common.h"
extern "C" const int D_00815CA0[];
class CC_001010E0 { public: char pad0[0x18]; virtual ~CC_001010E0(); CC_001010E0(); };
class C_0084A330 : public CC_001010E0 {
public:
    int f1C;
    C_0084A330();
    virtual ~C_0084A330();
};
C_0084A330::C_0084A330() : f1C(D_00815CA0[0]) {}
