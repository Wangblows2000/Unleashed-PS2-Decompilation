#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
struct M39 { f32 m[16]; };
struct Q39 { f32 a, b, c, d; };
class UnkVirt_00397080 {
public:
    char pad0[0x1C];
    virtual void v0();
    virtual f32 v1();
    char pad20[0xC0 - 0x20];
    M39 mC0;
    char pad100[0x1A0 - 0x100];
    f32 f1A0;
    char pad1A4[0x1F0 - 0x1A4];
    M39 m1F0;
    char pad230[0x280 - 0x230];
    Q39 q280;
    Q39 q290;
    int f2A0;
    f32 f2A4;
    f32 f2A8;
};
typedef UnkVirt_00397080 S39;
extern "C" f32 D_00870060;
extern "C" f32 D_008708B4;
extern "C" const f32 D_0087084C __attribute__((section(".sdata")));
extern "C" char D_007C2DD0[];
extern "C" void func_001FA490(M39*, const M39*);
extern "C" void func_001F9F00(M39*, f32);
extern "C" Q39 func_001F8B90(const M39*);
extern "C" C_0084A2C0 func_001F9D00(const M39*);
extern "C" void* func_00109970(S39*, int);
extern "C" void* func_00109540(S39*, int);
extern "C" void func_00212DD0(void*, const C_0084A2C0&);
extern "C" void func_002119A0(void*, void*);
extern "C" void func_0020F470(void*, f32);
extern "C" void func_001FE260(void*, M39*);
extern "C" void func_00398020(S39*);
extern "C" void func_00397080(S39* s) {
    M39 m;
    func_001FA490(&s->m1F0, &s->mC0);
    func_001F9F00(&s->m1F0, D_00870060 * -s->f1A0);
    func_001FA490(&m, &s->mC0);
    func_001F9F00(&m, D_008708B4);
    s->q280 = func_001F8B90(&m);
    s->q290 = func_001F8B90(&s->m1F0);
    s->f2A0 = 0;
    s->f2A4 = D_0087084C;
    s->f2A8 = 1.0f;
    func_00212DD0(func_00109970(s, 0), func_001F9D00(&s->m1F0));
    func_002119A0(func_00109970(s, 0), D_007C2DD0);
    void* x = func_00109970(s, 0);
    func_0020F470(x, s->v1());
    func_001FE260(func_00109540(s, 0), &s->m1F0);
    func_00398020(s);
}
