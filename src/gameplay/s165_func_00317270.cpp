#include "common.h"
extern "C" void* func_000D6BD0(u32);
extern "C" void func_001F94C0(void*);
extern "C" u8 D_00853F48[];
extern "C" u8 D_0084A2C0[];
struct V00317270 { f32 x, y, z; void* vt; };
struct O00317270 { void* vt; V00317270* p; };
extern "C" O00317270* CVectorSq_Construct(O00317270* self) {
    V00317270* p;
    self->vt = D_00853F48;
    if ((p = (V00317270*)func_000D6BD0(0x10)) != 0) {
        p->vt = D_0084A2C0;
        func_001F94C0(p);
    }
    self->p = p;
    return self;
}
/* CVectorSq_Construct was func_00317270 (address 0x00317270); evidence: analysis/naming/names.csv */
