#include "common.h"
extern "C" void* func_000D6BD0(u32 n);
extern "C" char D_00877120[];
extern "C" char D_00886980[];
extern "C" char* D_00872CD8;
extern "C" s8 D_00872C48;
extern "C" void TMainTask_Construct(void* p);
extern "C" void TMainTask_Destruct(void* p, s32 n);
extern "C" char D_0087C7C0[];
extern "C" char D_008869C0[];
extern "C" char* D_00872D88;
extern "C" s8 D_00872D50;
extern "C" void CMessageManager_Construct(void* p);
extern "C" void CMessageManager_Destruct(void* p, s32 n);
extern "C" void func_00539F80(void* p, void (*d)(void*, s32), void* r);
extern "C" void* func_000E5540(void* p, s32 n);
extern "C" void func_00109ED0(void* m, void* o);
extern "C" void func_000E5580(void* p, s32 n);
extern "C" void func_0067ECC8(void* p, s32 c, u32 n);
static inline char* GetTask() {
    if (D_00872CD8 == 0) {
        if (D_00872C48 == 0) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, TMainTask_Destruct, D_00886980);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    return D_00872CD8;
}
static inline char* GetMgr() {
    if (D_00872D88 == 0) {
        if (D_00872D50 == 0) {
            CMessageManager_Construct(D_0087C7C0);
            func_00539F80(D_0087C7C0, CMessageManager_Destruct, D_008869C0);
            D_00872D50 = 1;
        }
        D_00872D88 = D_0087C7C0;
    }
    return D_00872D88;
}
class CC_000E4520 { public: char pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); CC_000E4520(void* task); };
class CC_0010BA30 { public: char pad[0x28]; virtual void w0(); CC_0010BA30(); };
class CC_00222DC0 { public: char pad[0x10]; CC_00222DC0(); };
class CC_000D2930 { public: char pad[0x2C]; CC_000D2930(); };
class CC_00216C70 { public: char pad[0x18]; CC_00216C70(); };
class CC_003457F0 {
public:
    char pad[0xD0];
    CC_003457F0(void* owner);
    static void* operator new(u32 n) { return func_000D6BD0(n); }
};
class C_008546D0 : public CC_000E4520, public CC_0010BA30 {
public:
    char buf[0x104];
    CC_00222DC0 m150;
    CC_000D2930 m160;
    CC_00216C70 m18C;
    CC_00216C70 m1A4;
    CC_00216C70 m1BC;
    CC_003457F0* p1D4;
    CC_00216C70 m1D8;
    u8 f1F0;
    C_008546D0();
    virtual void v0();
    virtual void w0();
};
C_008546D0::C_008546D0() : CC_000E4520(func_000E5540(GetTask(), 0xD)), p1D4(0), f1F0(0) {
    func_00109ED0(GetMgr(), static_cast<CC_0010BA30*>(this));
    func_000E5580(this, 4);
    func_0067ECC8(buf, 0, 0x104);
    p1D4 = new CC_003457F0(this);
}
/* TResult_Construct was func_0033AED0 (address 0x0033AED0); evidence: analysis/naming/names.csv */
