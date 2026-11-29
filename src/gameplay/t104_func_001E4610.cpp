#include "common.h"
struct CO_000DCC90_000D2760 {
    u32 unk0;
    u32 unk4;
    u32 unk8;
    CO_000DCC90_000D2760(u32 a);
    ~CO_000DCC90_000D2760();
};
class UnkVirt_001E4610 {
public:
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
};
extern "C" u32 D_008710B4;
extern "C" u32 D_008710F8;
extern "C" u32 D_008710F4;
extern "C" u32 D_008710A8;
extern "C" u32 D_00871104;
extern "C" u32 D_00871110;
extern "C" s32 func_001E47D0(void* o);
extern "C" void* func_0016E820(void* o);
extern "C" s32 func_00100740(void* p, u32 id);
extern "C" void func_0016E760(void* o, CO_000DCC90_000D2760* t);
extern "C" void func_0016E570(void* o, CO_000DCC90_000D2760* t);
extern "C" s32 func_001856C0(void* o, s32 n);
extern "C" void func_001856E0(void* o, s32 n);
extern "C" s32 func_00184920(void* o);
extern "C" void func_0016EB80(void* o, void* p, s32 n);
extern "C" void func_00189070(void* o, void* p);
extern "C" void func_001E4CE0(void* o);
static inline s32 is(char* self, u32 idarg) {
    u32 id = idarg;
    void* p = func_0016E820(self);
    return func_00100740(p, id);
}
static inline void n2(char* self, u32 id) {
    CO_000DCC90_000D2760 t(id);
    func_0016E570(self, &t);
}
extern "C" s32 func_001E4610(char* self) {
    if (func_001E47D0(self)) {
        if (!is(self, D_008710B4) || !is(self, D_008710F8)) {
            {
                CO_000DCC90_000D2760 t(D_008710F4);
                func_0016E760(self, &t);
            }
            if (func_001856C0(self, 0x14)) n2(self, D_00871104);
        }
        if (!is(self, D_008710A8)) {
            CO_000DCC90_000D2760 t3(D_008710F4);
            func_0016E760(self, &t3);
        }
        {
            CO_000DCC90_000D2760 t4(D_00871110);
            func_0016E570(self, &t4);
        }
        func_001856E0(self, 0x36);
        func_001856E0(self, 0x43);
        if (func_00184920(self)) func_0016EB80(self, self + 0x4D4, 1);
        else func_0016EB80(self, self + 0x4B4, 1);
        func_001856E0(self, 0x43);
        ((UnkVirt_001E4610*)self)->v48();
        func_00189070(self, self + 0x1090);
        *(s32*)(self + 0x1080) = 0;
        func_001E4CE0(self);
    }
    return 1;
}
