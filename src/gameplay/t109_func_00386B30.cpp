#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
struct Cfg { char pad[0xC]; f32 fC; char pad2[4]; f32 f14; };
struct E86 { char pad[0x520]; char m520[0xA4C - 0x520]; s32 mA4C; C_0084A2C0 mA50; char pad2[0xA80 - 0xA60]; C_0084A2C0 mA80; };
struct S86 { char pad[0x5C]; s32 m5C; };
extern "C" char D_007EDAA8[];
extern "C" C_0084A2C0 D_007C2DD0;
extern "C" E86* func_00164070(S86* s);
extern "C" int func_002F9570();
extern "C" void func_0037E400(E86* e, char* s);
extern "C" C_0084A2C0 func_0037E6F0(E86* e);
extern "C" f32 func_001F94F0(const C_0084A2C0& a, void* b);
extern "C" C_0084A2C0 func_000DB420(C_0084A2C0* self, const C_0084A2C0& o);
extern "C" void func_0037F060(E86* e, int a, f32 f, int b, int c);
extern "C" C_0084A2C0 func_000ED2F0(void* a, const C_0084A2C0& b);
extern "C" void Vec3_Normalize(C_0084A2C0* v);
extern "C" void func_001F94D0(C_0084A2C0* v, f32 f);
extern "C" int func_0037E5C0(E86* e, C_0084A2C0* v);
extern "C" Cfg* func_002EDED0();
extern "C" int func_0037F210(E86* e, int a, int r, int n);
extern "C" void func_0037F260(E86* e);
extern "C" int func_0037F170(E86* e);
extern "C" void func_00380290(E86* e, const C_0084A2C0& v, int n);
extern "C" void func_00386B30(S86* s) {
    E86* e = func_00164070(s);
    if (!func_002F9570()) {
        func_0037E400(e, D_007EDAA8);
        return;
    }
    int st = s->m5C;
    if (st == 0) {
        f32 d = func_001F94F0(func_0037E6F0(e), e->m520);
        if (d >= 8.0f) {
            func_000DB420(&e->mA80, D_007C2DD0);
            func_0037F060(e, 7, 0.2f, 1, 0);
            s->m5C = 1;
        } else {
            C_0084A2C0 dir = func_000ED2F0(e->m520, func_0037E6F0(e));
            Vec3_Normalize(&dir);
            func_001F94D0(&dir, 10.0f);
            int r = func_0037E5C0(e, &dir);
            e->mA4C += func_0037F210(e, e->mA4C, r, (int)func_002EDED0()->f14);
            func_0037F260(e);
            e->mA80.x = e->mA50.x * func_002EDED0()->fC;
            e->mA80.z = e->mA50.z * func_002EDED0()->fC;
        }
    } else if (st == 1) {
        if (func_0037F170(e)) {
            func_00380290(e, func_0037E6F0(e), (int)func_002EDED0()->f14);
        }
    }
}
