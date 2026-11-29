#include "common.h"
struct S16 { u32 w0; char c[4]; u32 p; };
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(f32 a, f32 b, f32 c) : x(a), y(b), z(c) {} virtual ~C_0084A2C0() {} };
class UnkVirt_00492100 { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();  virtual void v36(s32 n); };
typedef UnkVirt_00492100 P;
#define B(o) (*(u8*)((char*)p + (o)))
struct X { char pad[8]; u32 f8; char padC[0x94 - 0xC]; f32 f94; f32 f98; };
extern "C" {
extern char* D_00872448;
extern char* D_00872444;
extern char* D_00872440;
P* func_00164070(void*);
f32* func_00164090(void*);
void func_0049E3D0(P*);
void func_000DCC90(S16*, char*);
void func_0016E760(P*, S16*);
void func_000D2760(S16*, s32);
void func_0049F7F0(P*, f32);
void func_0049FA00(P*, f32);
u32 func_001DB1A0(P*);
void func_0049FE30(P*);
void func_001E80D0(P*);
X* func_0016E100(P*);
s32 func_001E8070(P*);
void func_0049F960(P*);
f32 func_001F93B0(C_0084A2C0*);
void func_0049F9B0(P*, C_0084A2C0*);
}
extern "C" void func_00492100(void* self) {
    P* p = func_00164070(self);
    if (B(0x145E)) return;
    func_0049E3D0(p);
    if (!B(0x12C0)) {
        S16 s;
        func_000DCC90(&s, D_00872448);
        func_0016E760(p, &s);
        func_000D2760(&s, -1);
        return;
    }
    func_0049F7F0(p, *func_00164090(self));
    func_0049FA00(p, *func_00164090(self));
    if (*(u32*)((char*)p + 0x1350) < func_001DB1A0(p)) func_0049FE30(p);
    else func_001E80D0(p);
    X* x = func_0016E100(p);
    if (!B(0x12C7) && func_001E8070(p) && (x->f8 & 2)) {
        func_0049F960(p);
        S16 s;
        func_000DCC90(&s, D_00872444);
        func_0016E760(p, &s);
        func_000D2760(&s, -1);
        B(0x12C2) = 1;
    }
    if (!B(0x12C2)) {
        if (x->f8 & 4) {
            if (!B(0x1418)) {
                C_0084A2C0 v(x->f94, x->f98, 0.0f);
                if (func_001F93B0(&v) != 0.0f) {
                    func_0049F9B0(p, &v);
                    p->v36(9);
                }
            }
        } else if (x->f8 & 1) {
            S16 s;
            func_000DCC90(&s, D_00872440);
            func_0016E760(p, &s);
            func_000D2760(&s, -1);
        }
    }
}
