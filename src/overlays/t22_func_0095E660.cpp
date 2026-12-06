#include "common.h"
extern "C" void func_001F9760(void* d, const void* s);
struct CVector_ENM_NIGH {
    f32 x; f32 y; f32 z;
    CVector_ENM_NIGH(const CVector_ENM_NIGH& o) { func_001F9760(this, &o); }
    virtual ~CVector_ENM_NIGH() {}
};
class UnkVirt_0095E660 {
public:
    char pad[0x1C];
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4();
    virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void* v24();
};
struct S : public UnkVirt_0095E660 {
    char pad0[0x520 - 0x20];
    CVector_ENM_NIGH v520;
    char pad1[0x99C - 0x530];
    char m99C[0xA2C - 0x99C];
    s32 fA2C;
    char pad2[0xB20 - 0xA30];
    u8 bB20;
    char pad3[0xC28 - 0xB21];
    char mC28[4];
};
extern "C" {
extern s32 D_00873108;
s32 func_00278A00(S* s);
s32 func_00405CD0(void* p);
s32 func_001F7B00(S* s);
void func_001F7C00(S* s, s32 a);
void func_0023B0D0(S* s, s32 a);
void func_0023B010(S* s, void* m);
void func_00278B20(S* s, void* p);
f32 func_001F94F0(const CVector_ENM_NIGH* a, const CVector_ENM_NIGH* b);
}
extern "C" CVector_ENM_NIGH func_0095ED10(S* s);
extern "C" s32 func_0095E660(S* s) {
    if (D_00873108) {
        *(u16*)((char*)s + 4) |= 1;
        return 0;
    }
    CVector_ENM_NIGH v(s->v520);
    if (s->bB20 == 1) {
        if (!(u8)func_00278A00(s)) return 0;
        if (!func_00405CD0(s->mC28)) return 0;
        s->bB20 = 0;
    }
    if (!func_001F7B00(s)) {
        if (func_001F94F0(&s->v520, &func_0095ED10(s)) >= 10.0f) {
            func_001F7C00(s, 0);
            s->fA2C = 0;
            func_0023B0D0(s, 0);
            func_0023B010(s, s->v24());
            func_00278B20(s, s->m99C);
            return 0;
        }
    }
    func_001F7C00(s, 1);
    s->fA2C = 1;
    func_0023B0D0(s, 1);
    return 1;
}
