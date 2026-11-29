#include "common.h"
extern "C" void func_000D6BF0(void* p);
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
typedef C_0084A2C0 V;
struct Y1 { char p[0x10]; V a; V b; char p2[0x10]; V c; V d; };
struct Y3 { char p[0x10]; V a; V b; V c; V d; char p2[0x10]; V e; V f; };
struct Unk_00388010 {
    char pad[0x10];
    union { Y3 c; Y1 b; Y1 a; };
    ~Unk_00388010();
    void operator delete(void* p) { func_000D6BF0(p); }
};
Unk_00388010::~Unk_00388010() {}
