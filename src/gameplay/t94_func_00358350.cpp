#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
class C_00854B30 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18();
    virtual void v19(int, int);
};
struct P48 { int w[18]; };
extern "C" s8 D_00872C48;
extern "C" char* D_00872CD8;
extern "C" char D_00877120[];
extern "C" char D_00886B00[];
extern "C" char D_00854B30[];
extern "C" char D_00854B60[];
extern "C" void TMainTask_Construct(void*);
extern "C" void TMainTask_Destruct(void*, int);
extern "C" void func_00539F80(void*, void*, void*);
extern "C" int func_000E5540(void*, int);
extern "C" void Gimmick_Construct2(void*, P48*, int);
extern "C" void NNModel_Construct(void*);
extern "C" void NNTexList_Construct(void*);
extern "C" void func_002F3960(void*);
extern "C" void func_00358730(void*);
extern "C" void func_00358800(void*);
extern "C" void func_00358F60(void*);
extern "C" C_0084A2C0 func_001F9D00(void*);
extern "C" void func_001F80F0(void*, const C_0084A2C0&);
inline char* inst() {
    if (!D_00872CD8) {
        if (!D_00872C48) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, (void*)TMainTask_Destruct, D_00886B00);
            D_00872C48 = 1;
        }
        D_00872CD8 = D_00877120;
    }
    return D_00872CD8;
}
extern "C" char* GimEvilPendulum_Construct(char* s, P48* p) {
    Gimmick_Construct2(s, p, func_000E5540(inst(), 8));
    *(void**)(s + 0x1C) = D_00854B30;
    *(void**)(s + 0x48) = D_00854B60;
    s[0x170] = 0;
    *(P48*)(s + 0x174) = *p;
    NNModel_Construct(s + 0x1BC);
    NNTexList_Construct(s + 0x1DC);
    *(int*)(s + 0x1F4) = 0;
    *(int*)(s + 0x1F8) = 0;
    func_002F3960(s + 0x1FC);
    *(int*)(s + 0x200) = -1;
    *(int*)(s + 0x204) = -1;
    func_00358730(s);
    func_00358800(s);
    func_00358F60(s);
    func_001F80F0(s, func_001F9D00(s + 0xC0));
    ((C_00854B30*)s)->v19(2, 2000);
    return s;
}
/* GimEvilPendulum_Construct was func_00358350 (address 0x00358350); evidence: analysis/naming/names.csv */
