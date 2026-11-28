// Family template: r = (*(P**)(self+@N0@))->slot34(); func_@A0@(arg, r + 0x20); P has (arg0 kept); object is arg1; its vptr at +0x1C. Names unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct W19P_@SELF@ {
    u8 pad[0x1C];
    virtual void* unk_v0();
    virtual void* unk_v1();
    virtual void* unk_v2();
    virtual void* unk_v3();
    virtual void* unk_v4();
    virtual void* unk_v5();
    virtual void* unk_v6();
    virtual void* unk_v7();
    virtual void* unk_v8();
    virtual void* unk_v9();
    virtual void* unk_v10();
    virtual void* unk_v11();
    virtual void* unk_v12();
    virtual void* unk_v13();
    virtual void* unk_v14();
    virtual void* unk_v15();
    virtual void* unk_v16();
    virtual void* unk_v17();
    virtual void* unk_v18();
    virtual void* unk_v19();
    virtual void* unk_v20();
    virtual void* unk_v21();
    virtual void* unk_v22();
    virtual void* unk_v23();
    virtual void* unk_v24();
    virtual void* unk_v25();
    virtual void* unk_v26();
    virtual void* unk_v27();
    virtual void* unk_v28();
    virtual void* unk_v29();
    virtual void* unk_v30();
    virtual void* unk_v31();
    virtual void* unk_v32();
    virtual void* unk_v33();
    virtual void* unk_v34();
};
extern "C" void func_@A0@(u8* a, u8* r);
extern "C" void func_@SELF@(u8* arg, u8* self) {
    u8* r = (u8*)(*(W19P_@SELF@**)(self + @N0@))->unk_v34();
    func_@A0@(arg, r + 0x20);
}
