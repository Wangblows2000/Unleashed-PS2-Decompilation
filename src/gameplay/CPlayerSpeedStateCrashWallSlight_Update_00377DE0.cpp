#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
struct Str16 { char b[16]; };
extern "C" void* func_00164070();
extern "C" void func_0020A3C0(void* self);
extern "C" int func_0016E260(void* h);
extern "C" void func_0016E2C0(void* h, int id);
extern "C" CVector func_00183250(void* h);
extern "C" f32 func_0017F480(void* h);
extern "C" void func_001F9840(void* v, void* s, f32 a, f32 b);
extern "C" void func_001832D0(void* h, void* v);
extern "C" f32 func_001F93A0(void* v);
extern "C" void func_000DCC90(void* d, void* s);
extern "C" void func_0016E760(void* h, void* s);
extern "C" void func_000D2760(void* s, int f);
extern "C" u8 D_007C2DD0[];
extern "C" void* D_00871B70;
extern "C" f32 D_008701CC;
struct S117W { char pad[0x78]; u8 flag; };
extern "C" void CPlayerSpeedStateCrashWallSlight_Update(S117W* self) {
    Str16 s;
    void* h = func_00164070();
    func_0020A3C0(self);
    if (self->flag == 0) {
        if (func_0016E260(h) == 0) return;
        func_0016E2C0(h, 0x38);
        self->flag = 1;
        return;
    }
    {
        CVector a = func_00183250(h);
        func_001F9840(&a, D_007C2DD0, 16.5f, func_0017F480(h));
        func_001832D0(h, &a);
    }
    bool c;
    {
        CVector b = func_00183250(h);
        c = func_001F93A0(&b) < D_008701CC;
    }
    if (c) {
        func_000DCC90(&s, D_00871B70);
        func_0016E760(h, &s);
        func_000D2760(&s, -1);
    }
}
/* CPlayerSpeedStateCrashWallSlight_Update was func_00377DE0 (address 0x00377DE0); evidence: analysis/naming/names.csv */
