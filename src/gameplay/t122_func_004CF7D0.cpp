#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
struct Q { f32 x, y, z, w; };
struct M40 { char b[0x40]; };
class UnkVirt_004CF7D0 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(s32 a); };
class S0 { public: char pad[0x1C]; virtual void v0(); virtual f32 v1(); };
class S : public S0 { public: char p2[0xC0 - 0x20]; M40 mC0; char p3[0x1A0 - 0x100]; s32 m1A0; char p4[0x20C - 0x1A4]; s32 m20C; s32 m210; s32 m214; };
extern "C" {
extern char* D_00873944;
void func_001096B0(S* s, s32 a);
UnkVirt_004CF7D0* func_00109970(S* s, s32 i);
UnkVirt_004CF7D0* func_00109540(S* s, s32 i);
void func_001091E0(S* s, s32 a);
C_0084A2C0 func_001F9D00(const M40* m);
Q func_001F8B90(const M40* m);
void func_00212DD0(UnkVirt_004CF7D0* o, const C_0084A2C0& v);
void func_00211690(UnkVirt_004CF7D0* o, const Q& v);
void func_002119A0(UnkVirt_004CF7D0* o, const C_0084A2C0& v);
void func_0020F470(UnkVirt_004CF7D0* o, f32 f);
}
inline void Do(S* self, s32 i) {
    func_00109970(self, i)->v3(self->m214);
    func_00212DD0(func_00109970(self, i), func_001F9D00(&self->mC0));
    UnkVirt_004CF7D0* o = func_00109970(self, i);
    func_00211690(o, func_001F8B90(&self->mC0));
    func_002119A0(func_00109970(self, i), C_0084A2C0(0.0f, 0.0f, 0.0f));
    UnkVirt_004CF7D0* o2 = func_00109970(self, i);
    func_0020F470(o2, self->v1());
}
extern "C" void func_004CF7D0(S* self) {
    int j = self->m1A0 << 2;
    char* t = (char*)(j + (int)D_00873944);
    s32 a = *(s32*)(t + 0x30);
    s32 b = *(s32*)(t + 0x40);
    s32 c = *(s32*)(t + 0x50);
    func_001096B0(self, *(s32*)(t + 0x20));
    func_001096B0(self, a);
    Do(self, 0);
    Do(self, 1);
    func_001091E0(self, b);
    func_00109540(self, 0)->v3(self->m20C);
    func_001091E0(self, c);
    func_00109540(self, 1)->v3(self->m210);
}
