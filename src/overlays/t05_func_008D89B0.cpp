#include "common.h"
struct P8D89B0 {
    void func_008D7CF0();
    void func_008D8730();
};
extern "C" char D_007C2DD0[];
extern "C" void func_008D59F0(P8D89B0* self, void* name);
extern "C" void func_008D89B0(P8D89B0* self) {
    func_008D59F0(self, D_007C2DD0);
    *(f32*)((u8*)self + 0xA28) -= 1.0f;
    void (P8D89B0::*tbl[2])() = { &P8D89B0::func_008D7CF0, &P8D89B0::func_008D8730 };
    (self->*tbl[*(s32*)((u8*)self + 0xA04)])();
}
