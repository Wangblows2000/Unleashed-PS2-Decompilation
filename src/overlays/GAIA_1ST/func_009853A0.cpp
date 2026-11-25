#include "common.h"
struct G { u8 p0[0x5C]; void* unk5C; };
extern "C" G* D_00872D94;
extern "C" void func_00399D20(void* p);
extern "C" void func_009853A0() {
    func_00399D20(D_00872D94->unk5C);
}
