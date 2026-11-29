#include "common.h"
extern "C" int func_0018A450(void*);
extern "C" void func_001D9750(void*);
extern "C" void func_001D9240(void*, u32);
extern "C" int func_00167510(int, void*, void*, int);
extern "C" u32 func_001E98B0(int);
extern "C" u32 func_001DB1A0(void*);
extern "C" void func_000DCC90(void*, void*);
extern "C" void func_000D2760(void*, int);
extern "C" u32 D_00872F3C;
extern "C" char D_007BDD20[];
class B { public: virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35(void*); virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39(); virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43(); virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47(); virtual void v48(); char pad[0x114 - 4]; int h; char pad2[0xDF0 - 0x118]; u32 x; u32 y; };
extern "C" void func_001D9010(B* s, u32 dt) {
    if (func_0018A450(s)) return;
    s->x += dt; if (s->x > 0x3E7) s->x = 0x3E7;
    s->y += dt;
    func_001D9750(s);
    func_001D9240(s, dt);
    s->v48();
    int a; f32 b;
    u32 d;
    if (func_00167510(s->h, &a, &b, 0xAC)) d = (u32)(b * (f32)func_001E98B0(a));
    else d = D_00872F3C;
    if (func_001DB1A0(s) % d == 0) {
        struct { s64 pre; s64 a, b; } l;
        func_000DCC90(&l.a, D_007BDD20);
        s->v35(&l.a);
        func_000D2760(&l.a, -1);
    }
}
