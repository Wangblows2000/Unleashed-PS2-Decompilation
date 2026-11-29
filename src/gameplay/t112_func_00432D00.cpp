#include "common.h"
struct C_0084A2C0 {
    f32 x, y, z;
    C_0084A2C0() {}
    virtual ~C_0084A2C0() {}
};
struct Q432D00 { f32 v[4]; };
struct R432D00 { char pad[0x14]; s32 f14; s32 f18; };
class UnkVirt_00432D00 {
public:
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(s32 a);
};
struct CC_001FE690 { char b[0x10]; CC_001FE690(); };
struct CC_001FE960 { char b[0x10]; CC_001FE960(s32 n); };
class S432D00 {
public:
    char pad[0x1C];
    virtual void v0(); virtual f32 v1();
    char pad2[0xC0 - 0x20]; char unkC0[0xB8]; char unk178[0xC]; char unk184[0x18]; s32 unk19C;
};
extern "C" const s16 D_007F9A58[];
extern s32 D_00872FA0;
extern "C" char D_007C2DD0[];
extern "C" void* func_001F7D20(s32 a);
extern "C" void func_00517E30(C_0084A2C0* d, void* s);
extern "C" void func_00516E40(Q432D00* d, void* s);
extern "C" R432D00* func_000FDA10(void* p, s32 i);
extern "C" void func_001095A0(S432D00* s, s32 a, s32 b);
extern "C" void func_00109110(S432D00* s, s32 a, s32 b);
extern "C" UnkVirt_00432D00* func_00109970(S432D00* s, s32 i);
extern "C" UnkVirt_00432D00* func_00109540(S432D00* s, s32 i);
extern "C" void func_00212DD0(void* p, C_0084A2C0* v);
extern "C" void func_00211690(void* p, Q432D00* q);
extern "C" void func_002119A0(void* p, void* s);
extern "C" void func_0020F470(void* p, f32 f);
extern "C" s32 func_001FEE70(const CC_001FE690& a, const CC_001FE960& b);
extern "C" void func_001FE260(void* p, void* s);
inline s32 g14(void* r, s32 i) { return func_000FDA10(func_000FDA10(r, 3), i)->f14; }
inline s32 g18(void* r, s32 i) { return func_000FDA10(func_000FDA10(r, 3), i)->f18; }
extern "C" void func_00432D00(S432D00* self) {
    void* r = func_001F7D20(D_007F9A58[self->unk19C]);
    {
        C_0084A2C0 v;
        func_00517E30(&v, self->unk178);
        Q432D00 q;
        func_00516E40(&q, self->unk184);
        func_001095A0(self, g14(r, 0), g18(r, 0));
        func_00109970(self, 0)->v3(D_00872FA0);
        func_00212DD0(func_00109970(self, 0), &v);
        func_00211690(func_00109970(self, 0), &q);
        func_002119A0(func_00109970(self, 0), D_007C2DD0);
        UnkVirt_00432D00* p = func_00109970(self, 0);
        func_0020F470(p, self->v1());
    }
    func_00109110(self, g14(r, 1), g18(r, 1));
    UnkVirt_00432D00* m = func_00109540(self, 0);
    m->v3(func_001FEE70(CC_001FE690(), CC_001FE960(0x10)));
    func_001FE260(func_00109540(self, 0), self->unkC0);
}
