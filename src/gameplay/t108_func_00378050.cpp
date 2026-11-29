#include "common.h"
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
struct M64 { char b[64]; };
struct Q { f32 x, y, z, w; };
struct V12 { int a, b, c; };
extern "C" void* D_00871B74;
extern "C" void func_000DCC90(V12*, void*);
extern "C" void func_000D2760(V12*, int);
extern "C" char* func_00164070(void*);
extern "C" int func_001857D0(void*, void*);
extern "C" int func_00178630(void*, int);
extern "C" C_0084A2C0 func_00185FB0(void*);
extern "C" C_0084A2C0 func_00185F90(void*);
extern "C" C_0084A2C0 func_003782D0(void*, const C_0084A2C0&, const C_0084A2C0&);
extern "C" void* func_00184120(void*);
extern "C" void func_001FA1B0(M64*, void*);
extern "C" void func_001FA0E0(M64*);
extern "C" C_0084A2C0 func_0016E680(void*);
extern "C" C_0084A2C0 func_001F93C0(const C_0084A2C0&);
extern "C" C_0084A2C0 func_001FA620(const M64&, const C_0084A2C0&);
extern "C" Q func_001F8BE0(const C_0084A2C0&, const C_0084A2C0&);
extern "C" void func_001EF500(void*, const Q&);
extern "C" void func_001859B0(void*, const C_0084A2C0&);
extern "C" void func_0016E760(void*, V12*);
extern "C" void func_00176D90(void*);
extern "C" void func_00378050(void* self) {
    char* o = func_00164070(self);
    if (func_001857D0(func_00164070(self), self) != 0) return;
    if (func_00178630(o + 0x120, 6) != 0) {
        C_0084A2C0 v = func_003782D0(self, func_00185FB0(o), func_00185F90(o));
        M64 m;
        func_001FA1B0(&m, func_00184120(o));
        func_001FA0E0(&m);
        C_0084A2C0 d = func_001FA620(m, func_001F93C0(func_0016E680(o)));
        d.y = 0.0f;
        C_0084A2C0 c = func_001FA620(m, func_001F93C0(v));
        c.y = 0.0f;
        void* p = *(void**)(o + 0xD0);
        func_001EF500(p, func_001F8BE0(d, c));
    } else {
        {
            C_0084A2C0 u = func_003782D0(self, func_00185FB0(o), func_00185F90(o));
            func_001859B0(o, u);
        }
        V12 t; func_000DCC90(&t, D_00871B74); func_0016E760(o, &t); func_000D2760(&t, -1);
        return;
    }
    func_00176D90(self);
}
