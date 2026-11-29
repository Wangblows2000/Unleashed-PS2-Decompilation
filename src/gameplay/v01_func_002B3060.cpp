#include "common.h"
extern "C" void func_000D6BF0(void* p);
extern "C" void func_000FAF80(void*);
extern s32 D_00873258;
extern s8 D_00873254;
extern "C" char D_008855F0[];
inline void operator delete(void* p) { func_000D6BF0(p); }
class C_0084A2C0 { public: f32 x, y, z; virtual ~C_0084A2C0() {} };
class SpCounted {
public:
    long use; long weak;
    virtual void v0(); virtual void dispose(); virtual void destroy();
    void weak_release() { if (--weak == 0) destroy(); }
    void release() { if (--use == 0) { dispose(); weak_release(); } }
};
struct Cnt { SpCounted* pi; ~Cnt() { if (pi != 0) pi->release(); } };
struct Sp { void* px; Cnt pn; };
class CD_000F78D0 { public: virtual ~CD_000F78D0(); };
class C_0084AC70 : public CD_000F78D0 { public: virtual ~C_0084AC70() {} };
class C_00852AD0 : public C_0084AC70 {
public:
    char pad4[0x58]; u8 x5C; char pad5D[3];
    Sp x60; Sp x68; Sp x70; char pad78[8];
    C_0084A2C0 x80; C_0084A2C0 x90; C_0084A2C0 xA0; char padB0[0x10];
    C_0084A2C0 xC0; char padD0[0x10]; C_0084A2C0 xE0; C_0084A2C0 xF0; C_0084A2C0 x100;
    C_0084A2C0 x110; C_0084A2C0 x120; char pad130[0x10]; C_0084A2C0 x140;
    virtual ~C_00852AD0();
};
C_00852AD0::~C_00852AD0() {
    if (x5C) {
        if (D_00873258 > 0) {
            if (--D_00873258 == 0) {
                func_000FAF80(D_008855F0);
                D_00873254 = 0;
            }
            x5C = 0;
        }
    }
}
