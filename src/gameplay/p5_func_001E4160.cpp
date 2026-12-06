#include "common.h"
struct UnkObj_001E4160 {
    char pad[0x114];
    void* p114;
};
extern "C" s32 func_00167510(void* o, void** e, f32* out, s32 key);
extern "C" u32 func_00193130(void* e);
extern "C" s32 func_001856C0(void* h, s32 id);
extern "C" u8 D_00872F40;
extern "C" s32 func_001E4160(UnkObj_001E4160* s) {
    void* e;
    f32 sc;
    u8 r;
    if (func_00167510(s->p114, &e, &sc, 0x131)) r = (bool)(sc * (f32)func_00193130(e));
    else r = D_00872F40;
    if (r) {
        if (func_001856C0(s, 0x3C)) {
            if (func_001856C0(s, 0x14)) return 1;
        } else {
            if (func_001856C0(s, 0x14)) {
                if (func_001856C0(s, 0x3D)) return 1;
            }
        }
    }
    return 0;
}
