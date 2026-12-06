#include "common.h"
extern "C" void TMainTask_Destruct();
extern "C" u8 D_00898100[];
extern "C" void TMainTask_Construct(void*);
extern "C" void func_00539F80(void*, void(*)(), void*);
extern "C" void* func_000E5540(void*, int);
extern "C" void Gimmick_Construct2(void*, void*, void*);
extern "C" void NNModel_Construct(void*);
extern "C" void NNTexList_Construct(void*);
extern "C" void func_00487B70(void*);
extern "C" void func_00487C20(void*);
extern "C" void func_00487D90(void*);
extern "C" void NNMotion_Construct(void*);
extern "C" void func_001F80F0(void*, void*);
extern "C" u8 D_00877120[];
extern "C" void func_001F94C0(void*);
extern "C" u8 D_0084A2C0[];
extern "C" u8 D_0085AA90[], D_0085AAC0[];
extern "C" void* D_008722D8;
extern "C" s8 D_00872248;
class CC_001F94C0 { public: char pad[0xC]; CC_001F94C0(); };
class C_0084A2C0 : public CC_001F94C0 { public: virtual ~C_0084A2C0() {} };
inline void* operator new(unsigned int, void* p) { return p; }
struct T0 { char pad[0xC]; virtual ~T0() {} };
extern "C" T0 func_001F9D00(void*);
static inline void* G() {
    if (!D_008722D8) {
        if (!D_00872248) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, TMainTask_Destruct, D_00898100);
            D_00872248 = 1;
        }
        D_008722D8 = D_00877120;
    }
    return D_008722D8;
}
struct S96 { int w[24]; };
class Obj { public: char q0[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(int,int); virtual void v20(); virtual void v21(int,int); };
struct Ob2 { char p0[0x1C]; void* v1c; char p1[0x28]; void* v48; char p2[0x124]; S96 c170; char p4[0x230-0x1D0]; u8 b230, b231, b232; char p5[0x8D]; s32 w2c0, w2c4; };
extern "C" Obj* GimEvilBigElevator_Construct(Obj* so, S96* src) {
    Ob2* s = (Ob2*)so;
    Gimmick_Construct2(s, src, func_000E5540(G(), 8));
    s->v1c = D_0085AA90;
    s->v48 = D_0085AAC0;
    s->c170 = *src;
    NNModel_Construct((char*)s + 0x1D0);
    NNTexList_Construct((char*)s + 0x1F0);
    NNMotion_Construct((char*)s + 0x208);
    s->b230 = 0; s->b231 = 0; s->b232 = 0;
    char* q = (char*)s + 0x240;
    *(void**)(q + 0xC) = D_0084A2C0; func_001F94C0(q + 0x0);
    *(void**)(q + 0x1C) = D_0084A2C0; func_001F94C0(q + 0x10);
    *(void**)(q + 0x2C) = D_0084A2C0; func_001F94C0(q + 0x20);
    *(void**)(q + 0x3C) = D_0084A2C0; func_001F94C0(q + 0x30);
    *(void**)((char*)s + 0x2AC) = D_0084A2C0; func_001F94C0((char*)s + 0x2A0);
    *(void**)((char*)s + 0x2BC) = D_0084A2C0; func_001F94C0((char*)s + 0x2B0);
    s->w2c0 = -1; s->w2c4 = -1;
    func_00487B70(s); func_00487C20(s); func_00487D90(s);
    { T0 t = func_001F9D00((char*)s + 0xC0);
    func_001F80F0(s, &t); }
    so->v19(2, 0x7D0);
    so->v21(4, 0x7D0);
    return so;
}
