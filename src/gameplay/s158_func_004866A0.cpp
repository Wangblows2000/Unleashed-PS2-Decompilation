#include "common.h"
extern "C" void TMainTask_Destruct();
extern "C" u8 D_008980D0[];
extern "C" void TMainTask_Construct(void*);
extern "C" void func_00539F80(void*, void(*)(), void*);
extern "C" void* func_000E5540(void*, int);
extern "C" void Gimmick_Construct2(void*, void*, void*);
extern "C" void NNModel_Construct(void*);
extern "C" void NNTexList_Construct(void*);
extern "C" void* func_000D6BD0(unsigned int);
extern "C" void TObject_Construct(void*, void*);
extern "C" void* func_00552A30(void*, int, int);
extern "C" void* hkpSphereShape_Construct(void*, f32);
extern "C" void func_00486A60(void*);
extern "C" void func_00486B10(void*);
extern "C" void func_00486BA0(void*);
extern "C" void func_001F80F0(void*, void*);
extern "C" u8 D_00877120[];
extern "C" u8 D_0085A9A0[], D_0085A9D0[], D_0085AA60[];
extern "C" void* D_008722D8;
extern "C" s8 D_00872248;
extern "C" s32 D_0087382C;
extern "C" void* D_00873828;
extern "C" void* D_00872F58;
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_001F9D00(void*);
static inline void* G() {
    if (!D_008722D8) {
        if (!D_00872248) {
            TMainTask_Construct(D_00877120);
            func_00539F80(D_00877120, TMainTask_Destruct, D_008980D0);
            D_00872248 = 1;
        }
        D_008722D8 = D_00877120;
    }
    return D_008722D8;
}
struct S48 { int w[12]; };
class Obj { public: char q0[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(int,int); };
struct Ob2 { char p0[0x1C]; void* v1c; char p1[0x28]; void* v48; char p2[0x124]; u8 b170; char p3[3]; S48 c174; char p4[0x1DC-0x1A4]; u8 b1dc; u8 b1dd; char p5[2]; s32 w1e0; };
extern "C" Obj* GimSonicBar_Construct(Obj* so, S48* src) {
    Ob2* s = (Ob2*)so;
    Gimmick_Construct2(s, src, func_000E5540(G(), 8));
    s->v1c = D_0085A9A0;
    s->v48 = D_0085A9D0;
    s->b170 = 0;
    s->c174 = *src;
    NNModel_Construct((char*)s + 0x1A4);
    NNTexList_Construct((char*)s + 0x1C4);
    s->b1dc = 0; s->b1dd = 0; s->w1e0 = 0;
    D_0087382C = D_0087382C + 1;
    if (!D_00873828) {
        char* p;
        if ((p = (char*)func_000D6BD0(0x24)) != 0) {
            TObject_Construct(p, func_000E5540(G(), 3));
            *(void**)(p + 0x1C) = D_0085AA60;
            *(void**)(p + 0x20) = 0;
            char* q = (char*)func_00552A30(D_00872F58, 0x20, 0x26);
            *(short*)(q + 4) = 0x20;
            if (q) q = (char*)hkpSphereShape_Construct(q, 0.5f);
            *(void**)(p + 0x20) = q;
        }
        D_00873828 = p;
    }
    func_00486A60(s); func_00486B10(s); func_00486BA0(s);
    { C_0084A2C0 t = func_001F9D00((char*)s + 0xC0);
    func_001F80F0(s, &t); }
    so->v19(2, 0x7D0);
    return so;
}
