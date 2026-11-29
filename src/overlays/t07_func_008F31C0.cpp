#include "common.h"
struct V3 { f32 v[3]; };
extern "C" V3 func_001F97A0(void* p);
extern "C" void func_002C5D30(s32 id, V3* v, s32 a, s32 b, f32 f);
extern "C" void* D_008713BC;
extern "C" u8* D_00872F48;
inline void Play(u8* self, s32 id) {
    if (D_008713BC && *(s32*)(D_00872F48 + 0x34) == 0) {
        V3 t;
        t = func_001F97A0(self + 0x520);
        func_002C5D30(id, &t, 0, 0, 0.0f);
    }
}
extern "C" void func_008F31C0(u8* self, s32 kind) {
    V3 u;
    u = func_001F97A0(self + 0x520);
    switch (kind) {
    case 0:
        Play(self, 0x329AE);
        break;
    case 1:
        Play(self, 0x429AE);
        break;
    case 2:
        Play(self, 0x529AE);
        break;
    }
}
