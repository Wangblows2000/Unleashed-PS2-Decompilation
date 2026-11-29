#include "common.h"
extern "C" void func_001F9760(void*, const void*);
class C_0084A2C0 { public: f32 x, y, z; C_0084A2C0(const C_0084A2C0& o) { func_001F9760(this, &o); } virtual ~C_0084A2C0() {} };
extern "C" const C_0084A2C0 D_007C2DD0;
extern "C" void* func_00164070();
extern "C" void func_0016E2C0(void*, int);
extern "C" void func_001856D0(void*, int);
extern "C" void func_001856E0(void*, int);
extern "C" void func_00191DF0(void*);
extern "C" C_0084A2C0 func_00189010(void*);
extern "C" C_0084A2C0 func_0016FF70(const C_0084A2C0&);
extern "C" void func_001F94D0(C_0084A2C0*, f32);
extern "C" void func_001832D0(void*, C_0084A2C0*);
extern "C" void func_00183660(void*);
extern "C" void func_00185AB0(void*, f32);
struct S_004E6370 { char pad[0x68]; u8 b68; f32 f6C; u8 b70; u8 b71; };
extern "C" void func_004E6370(S_004E6370* self) {
    void* o = func_00164070();
    func_0016E2C0(o, 0x4E);
    func_001856D0(o, 0x24);
    func_00191DF0(o);
    {
        C_0084A2C0 a(D_007C2DD0);
        C_0084A2C0 b = func_0016FF70(func_00189010(o));
        func_001F94D0(&b, 8.0f);
        func_001832D0(o, &b);
        func_00183660(o);
    }
    func_00185AB0(o, -1.0f);
    func_001856D0(o, 5);
    func_001856D0(o, 0x15);
    func_001856E0(o, 0x1A);
    self->b68 = 1;
    self->f6C = 2.0f;
    self->b70 = 1;
    self->b71 = 0;
}
