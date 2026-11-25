#include "common.h"
struct U;
struct T { u8 p0[0x998]; U* unk998; };
extern "C" void func_00994750(U* u);
extern "C" s32 func_00987280(T* s) {
    func_00994750(s->unk998);
    return 1;
}
