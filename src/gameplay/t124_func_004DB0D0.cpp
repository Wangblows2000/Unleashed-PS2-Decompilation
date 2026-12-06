#include "common.h"
class CVector { public: f32 x, y, z; CVector(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~CVector() {} };
class Cnt { public: s64 use; s64 weak; virtual void v0(); virtual void dispose(); virtual void destroy();
    void release() { if (--use == 0) { dispose(); if (--weak == 0) destroy(); } } };
struct Count {
    Cnt* pi;
    Count(const Count& r) : pi(r.pi) { if (pi) pi->use++; }
    ~Count() { if (pi) pi->release(); }
};
struct SP {
    void* px; Count pn;
    SP(const SP& o) : px(o.px), pn(o.pn) {}
};
struct V3 { f32 x, y, z; };
struct M { char b[0x40]; } __attribute__((aligned(16)));
class CO_000DCC90_000D2760 { public: char pad[0xC]; CO_000DCC90_000D2760(const char* s); ~CO_000DCC90_000D2760(); };
typedef CO_000DCC90_000D2760 Str;
struct G { char pad[0xC4]; s32 fC4; char padC8[0x120 - 0xC8]; char m120[0x40]; };
struct O { char pad[0x8C]; f32 f8C; f32 f90; s32 f94; f32 f98; };
extern "C" {
void* func_00164070(O*);
SP Message_MsgShakeCamera_MakeSharedPtr_2(f32*, f32*, s32*, const CVector*, f32*);
void func_0016E8B0(void*, char*, s32, s32, SP);
void func_001FA490(M*, void*);
void func_001FA090(M*, f32, f32, f32);
void func_002AF3C0(void*);
void func_002AF400();
void func_00539F80(void*, void (*)(), void*);
s32 func_002AF780(void*, int, void*, int, int);
CVector func_0016DE60(void*);
void func_002C5D30(s32, V3*, s32, s32, f32);
void func_002C5C30(s32, s32, s32, s32);
void func_0016E760(void*, const Str&);
extern char D_0087C600[];
extern char D_008987E0[];
extern void* D_00873234;
extern s8 D_00872CEC;
extern G* D_00872F48;
extern char D_008055D0[];
extern char* D_0087279C;
}
inline void* getS() {
    if (!D_00873234) {
        if (!D_00872CEC) {
            func_002AF3C0(D_0087C600);
            func_00539F80(D_0087C600, func_002AF400, D_008987E0);
            D_00872CEC = 1;
        }
        D_00873234 = D_0087C600;
    }
    return D_00873234;
}
extern "C" s32 func_004DB0D0(O* self) {
    void* e = func_00164070(self);
    f32 a = 0.01f * self->f8C;
    f32 b = self->f90;
    s32 c = self->f94;
    f32 d = self->f98;
    V3 pos;
    M m;
    const CVector& up = CVector(0.0f, 1.0f, 0.0f);
    {
        SP r = Message_MsgShakeCamera_MakeSharedPtr_2(&a, &b, &c, &up, &d);
        func_0016E8B0(e, D_008055D0, 0xDC, D_00872F48->fC4, r);
    }
    func_001FA490(&m, D_00872F48->m120);
    func_001FA090(&m, 5.0f, 5.0f, 5.0f);
    func_002AF780(getS(), 0xD9, &m, 0, 0);
    {
        CVector t = func_0016DE60(e);
        pos.x = t.x; pos.y = t.y; pos.z = t.z;
    }
    func_002C5D30(0xC25AE, &pos, 0, 0, 0.0f);
    func_002C5C30(0x1A25A9, 0, 0, 0);
    func_0016E760(e, Str(D_0087279C));
    return 1;
}
