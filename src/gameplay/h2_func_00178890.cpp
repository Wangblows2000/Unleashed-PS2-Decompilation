#include "common.h"
struct H2Obj178890 {
    u8 unk0[4];
    s32 unk4;
    void* unk8;
};
extern "C" void func_0067ECC8(void* p, s32 zero, s32 size);
extern "C" H2Obj178890* func_00178890(H2Obj178890* self) {
    func_0067ECC8(self->unk8, 0, self->unk4 << 2);
    return self;
}
