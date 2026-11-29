#include "common.h"
struct A0 { char pad[0x1D0]; };
struct B2 { s32 x; };
struct Dv : A0, B2 {};
class UnkVirt_0016B270 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(void* a, Dv* d, s32 k, s32 z, u8 f);
    virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32();
    virtual Dv* v33();
    char pad2[0x128 - 0x20];
    u8 flag;
};
class UnkVirt_00872CAC {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void* v7();
};
extern "C" UnkVirt_00872CAC* D_00872CAC;
extern "C" void* func_0016C030(void* s);
extern "C" s32 func_0016EEE0(void* p);
extern "C" s32 func_0016EF10(void* p);
extern "C" void func_0015FA20(Dv* d);
extern "C" void func_0015FA30(Dv* d);
extern "C" void func_000D9510(void* p);
extern "C" void func_000D9530(B2* p);
extern "C" void func_001EF3E0(void* s);
extern "C" void func_0016B270(UnkVirt_0016B270* self) {
    if (func_0016EEE0(func_0016C030(self))) {
        self->flag = 0;
        return;
    }
    if (!func_0016EF10(func_0016C030(self))) {
        self->flag = 0;
        return;
    }
    Dv* d = self->v33();
    if (d) {
        func_0015FA20(d);
        func_000D9510(D_00872CAC->v7());
        func_000D9530(d);
        if (!self->flag) func_001EF3E0(self);
        self->v28((char*)self + 0x80, d, 0x307, 0, (s32)!self->flag);
        func_0015FA30(d);
    }
    self->flag = 0;
}
