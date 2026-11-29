#include "common.h"
struct S44AD { char pad[0xC0]; char v0C0[0x10]; char pad1[0x1A8 - 0xD0]; f32 v1A8; char pad2[0x24C - 0x1AC]; f32 v24C; s32 v250; u8 v254; u8 v255; };
extern "C" void* D_00872F48;
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_001F9D00(void*);
extern "C" f32 func_001F94F0(const C_0084A2C0&, void*);
extern "C" void func_0045FFB0(S44AD* self) {
    f32 f = func_001F94F0(func_001F9D00(self->v0C0), (char*)D_00872F48 + 0xD0);
    if (f < self->v1A8) {
        if (self->v250 == 0) {
            self->v250 = 1;
            self->v254 = 1;
            self->v24C = 0.0f;
            self->v255 = 0;
        }
    } else {
        self->v250 = 0;
    }
}
