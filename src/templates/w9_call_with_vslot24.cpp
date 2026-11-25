// Family template: func_@A0@(this, this->v24()) (virtual slot 24, vtable +0x68; vptr at +0x1C).
// SYMBOL: func_@SELF@
#include "common.h"
struct W9VObj24 {
    u8 unk0[0x1C];
    virtual void unk_v0();
    virtual void unk_v1();
    virtual void unk_v2();
    virtual void unk_v3();
    virtual void unk_v4();
    virtual void unk_v5();
    virtual void unk_v6();
    virtual void unk_v7();
    virtual void unk_v8();
    virtual void unk_v9();
    virtual void unk_v10();
    virtual void unk_v11();
    virtual void unk_v12();
    virtual void unk_v13();
    virtual void unk_v14();
    virtual void unk_v15();
    virtual void unk_v16();
    virtual void unk_v17();
    virtual void unk_v18();
    virtual void unk_v19();
    virtual void unk_v20();
    virtual void unk_v21();
    virtual void unk_v22();
    virtual void unk_v23();
    virtual u32 unk_v24();
};
extern "C" void func_@A0@(void* self, u32 v);
extern "C" void func_@SELF@(W9VObj24* self) {
    func_@A0@(self, self->unk_v24());
}
