// Family template: this->unkN0 = func_@A0@(this); p = this->unkN1; if (p) { if (this->unkN2) p->vslot38(this->unkN3, this+N4); } (vptr at +0x1C of p).
// SYMBOL: func_@SELF@
#include "common.h"
struct W22Base_@SELF@ { u8 unk0[0x1C]; };
struct W22P_@SELF@ : W22Base_@SELF@ {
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
    virtual void unk_v38(u32 a, void* b);
};
extern "C" u32 func_@A0@(void* self);
struct W22S_@SELF@ { u8 unk0[@N0@]; u32 unkR; };
extern "C" void func_@SELF@(u8* self) {
    *(u32*)(self + @N0@) = func_@A0@(self);
    W22P_@SELF@* p = *(W22P_@SELF@**)(self + @N1@);
    if (p) {
        if (*(u32*)(self + @N2@)) p->unk_v38(*(u32*)(self + @N3@), self + @N4@);
    }
}
