#include "common.h"
extern "C" const int D_00815CA0[];
class NNTexList {
public:
    virtual ~NNTexList();
    int f4, f8, fC, f10, f14;
    NNTexList();
};
NNTexList::NNTexList() : f4(0), f8(0), fC(0), f10(D_00815CA0[0]), f14(0) {}
