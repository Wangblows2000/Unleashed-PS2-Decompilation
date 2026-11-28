#include "common.h"
struct V3 { f32 v[3]; };
struct G { char pad[0xD0]; char r[1]; };
extern G* D_00872F48;
extern "C" V3 func_001F97A0(void* r);
extern "C" void func_001159E0(void* t, V3* v);
extern "C" void func_00115950(char* t, s32 m) {
    if (m == 1) {
        V3 v; v = func_001F97A0(D_00872F48->r);
        func_001159E0(t, &v);
    } else {
        for (s32 i = 0; i < *(s32*)(t + 0x10); i++) {
            *(u16*)(t + i * 4 + 0x22) = 0xFFFF;
        }
    }
}
