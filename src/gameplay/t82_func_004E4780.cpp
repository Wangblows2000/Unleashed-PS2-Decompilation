#include "common.h"
extern "C" void func_000D6BF0(void*);
extern "C" void func_003D7B40(void*);
extern "C" void func_000DA210(void*);
extern "C" s32 D_008739A0;
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
class CD_000E45D0 { public: char pad[0x1C]; virtual ~CD_000E45D0(); };
struct CD_000D2850 { char pad[0x284]; ~CD_000D2850(); };
struct CD_003D7AE0 { char pad[0x20]; ~CD_003D7AE0(); };
struct CD_000DA130 { char pad[0x18]; ~CD_000DA130(); };
class C_0085D140 : public CD_000E45D0 {
public:
    CD_000D2850 m20;
    CD_003D7AE0 a, b, c, d;
    CD_000DA130 e, f;
    char pad354[0xC];
    C_0084A2C0 v360, v370;
    virtual ~C_0085D140();
    static void operator delete(void* p) { func_000D6BF0(p); }
};
C_0085D140::~C_0085D140() {
    func_003D7B40(&a);
    func_003D7B40(&b);
    func_003D7B40(&c);
    func_000DA210(&e);
    func_000DA210(&f);
    D_008739A0 = 0;
}
