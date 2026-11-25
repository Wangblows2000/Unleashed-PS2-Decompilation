// Family template: t = f32 at this+@N0@; if t >= 0.0f call virtual slot 47 (vtable +0xC4; vptr at +0x1C) with t.
// SYMBOL: func_@SELF@
#include "common.h"
struct W9VObj47 {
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
    virtual void unk_v24();
    virtual void unk_v25();
    virtual void unk_v26();
    virtual void unk_v27();
    virtual void unk_v28();
    virtual void unk_v29();
    virtual void unk_v30();
    virtual void unk_v31();
    virtual void unk_v32();
    virtual void unk_v33();
    virtual void unk_v34();
    virtual void unk_v35();
    virtual void unk_v36();
    virtual void unk_v37();
    virtual void unk_v38();
    virtual void unk_v39();
    virtual void unk_v40();
    virtual void unk_v41();
    virtual void unk_v42();
    virtual void unk_v43();
    virtual void unk_v44();
    virtual void unk_v45();
    virtual void unk_v46();
    virtual void unk_v47(f32 t);
};
extern "C" void func_@SELF@(W9VObj47* self) {
    f32 t = *(f32*)((u8*)self + @N0@);
    if (t >= 0.0f) {
        self->unk_v47(t);
    }
}
