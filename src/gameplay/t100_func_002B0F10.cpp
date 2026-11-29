#include "common.h"
extern "C" void func_000D6BF0(void* p);
extern "C" void func_000FAF80(void* p);
extern "C" char D_008855C0[];
extern "C" s32 D_0087323C;
extern "C" u8 D_00873238;
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
class CD_000F78D0 { public: virtual ~CD_000F78D0(); };
class C_0084AC70 : public CD_000F78D0 { public: virtual ~C_0084AC70() {} };
struct Sub60 { char pad[0x10]; C_0084A2C0 v; };
class C_00852940 : public C_0084AC70 {
public:
    char pad4[0x58];
    u8 f5C;
    char pad5D[3];
    Sub60 s60;
    char pad80[0x10];
    C_0084A2C0 v90;
    C_0084A2C0 vA0;
    char padB0[0x10];
    C_0084A2C0 vC0;
    C_0084A2C0 vD0;
    C_0084A2C0 vE0;
    C_0084A2C0 vF0;
    C_0084A2C0 v100;
    C_0084A2C0 v110;
    virtual ~C_00852940();
    static void operator delete(void* p) { func_000D6BF0(p); }
};
C_00852940::~C_00852940() {
    if (f5C) {
        if (D_0087323C > 0) {
            if (--D_0087323C == 0) {
                func_000FAF80(D_008855C0);
                D_00873238 = 0;
            }
            f5C = 0;
        }
    }
}
