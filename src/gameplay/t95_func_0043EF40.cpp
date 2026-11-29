#include "common.h"
extern "C" void func_000DCC90(void* s, const char* c);
extern "C" void func_000D2760(void* s, s32 f);
struct Str { u32 flag; u32 pad; char* p; Str(const char* c) { func_000DCC90(this, c); } ~Str() { func_000D2760(this, -1); } };
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
struct Q { char pad[0xC]; s32 nC; char pad2[4]; s32 n14; };
struct S {
    char pad[0xA0]; u8 bA0; char pA1[3]; s32 nA4; u8 bA8; char pA9[7]; C_0084A2C0 vB0; u8 bC0; u8 bC1; char pC2[2];
    s32 nC4; s32 nC8; char pCC[0x268 - 0xCC]; u8 b268, b269, b26A, b26B; s32 n26C; f32 f270;
};
extern "C" const char* D_008720CC;
extern "C" const char* D_008720D0;
extern "C" void* func_00170A40();
extern "C" Q* func_001E6A40(void* p);
extern "C" void func_0016E5C0(void* p, const Str& s, f32 f);
extern "C" u8 func_001856C0(void* p, s32 n);
extern "C" C_0084A2C0 func_00188FA0(void* p);
extern "C" C_0084A2C0 func_000DB420(C_0084A2C0& a, const C_0084A2C0& b);
extern "C" void func_001856D0(void* p, s32 n);
extern "C" void func_0043F0B0(S* s, s32 f);
extern "C" f32 func_00189030(void* p);
extern "C" void func_0043EF40(S* s, s32 flag) {
    void* p = func_00170A40();
    Q* q = func_001E6A40(p);
    if (!flag && s->bC1) {
        func_0016E5C0(p, Str(D_008720CC), 0.0f);
        s->bC1 = 0;
    }
    s->nC4 = q->nC;
    s->nC8 = q->n14;
    s->nA4 = 0;
    s->bA0 = 0;
    s->bA8 = func_001856C0(p, 0x2D);
    if (s->nC8 == 1) {
        func_0016E5C0(p, Str(D_008720D0), 0.0f);
        s->bC1 = 1;
    }
    if (flag) func_000DB420(s->vB0, func_00188FA0(p));
    func_001856D0(p, 3);
    func_001856D0(p, 5);
    func_0043F0B0(s, flag);
    s->b268 = 0;
    s->b269 = 0;
    s->b26A = 0;
    s->b26B = 0;
    s->n26C = 0;
    s->f270 = func_00189030(p);
}
