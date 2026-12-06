#include "common.h"
struct T84Pmf {
    void func_003C5340();
    void func_003C54D0();
    void func_003C56D0();
    void func_003C5890();
};
extern "C" s32 func_001099E0(T84Pmf* s, s32 n);
extern "C" f32 func_001F7E30();
extern "C" void func_003D8670(void* p, f32 v);
extern "C" void GimEvilFieldWall_PushContactedObjects(T84Pmf* s);
extern "C" void func_003C5220(T84Pmf* self) {
    void (T84Pmf::*tbl[4])() = { &T84Pmf::func_003C5340, &T84Pmf::func_003C54D0, &T84Pmf::func_003C56D0, &T84Pmf::func_003C5890 };
    (self->*tbl[*(u8*)((u8*)self + 0x294)])();
    if (func_001099E0(self, 1)) {
        func_003D8670((u8*)self + 0x25C, func_001F7E30());
        GimEvilFieldWall_PushContactedObjects(self);
    }
}
