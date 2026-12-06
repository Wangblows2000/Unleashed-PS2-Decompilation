#include "common.h"
struct W19B { u32 d[4]; };
class S509 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(f32 f);
};
struct S2_330750 { u32 d[8]; };
extern S509 D_00877120;
extern W19B D_00886980;
extern S509* D_00872CD8;
extern s8 D_00872C48;
extern S2_330750 D_008771D0;
extern W19B D_00886970;
extern S2_330750* D_00872C64;
extern s8 D_00872C54;
extern "C" void TMainTask_Construct(S509*);
extern "C" void TMainTask_Destruct();
extern "C" void func_000D2F60(S2_330750*);
extern "C" void func_000D2F90();
extern "C" void func_00539F80(void* m, void (*d)(), W19B* b);
extern "C" void func_000E5460(S509*);
extern "C" void func_000E53B0(S509*);
extern "C" void func_000D3100(S2_330750*);
extern "C" void func_000D9040(void*);
extern "C" void func_003309A0(void*, s32);
extern "C" void func_000D6BF0(void*);
inline S509* inst() {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(&D_00877120);
            func_00539F80(&D_00877120, TMainTask_Destruct, &D_00886980);
            D_00872C48 = 1;
        }
        D_00872CD8 = &D_00877120;
    }
    return D_00872CD8;
}
inline S2_330750* inst2() {
    if (!D_00872C64) {
        if (!D_00872C54) {
            func_000D2F60(&D_008771D0);
            func_00539F80(&D_008771D0, func_000D2F90, &D_00886970);
            D_00872C54 = 1;
        }
        D_00872C64 = &D_008771D0;
    }
    return D_00872C64;
}
class CD_000D85F0 {
public:
    virtual ~CD_000D85F0();
};
class MLastResult : public CD_000D85F0 {
public:
    void* p4;
    virtual ~MLastResult();
    void operator delete(void* p) { func_000D6BF0(p); }
};
MLastResult::~MLastResult() {
    inst()->v3(1.0f);
    func_000E5460(inst());
    func_000E53B0(inst());
    func_000D3100(inst2());
    func_000D9040(this);
    func_003309A0(p4, 1);
}
