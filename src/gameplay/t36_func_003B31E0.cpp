#include "common.h"
extern "C" bool D_00873474;
struct In3B31E0 { char pad[0xA78]; f32 v; };
struct S3B31E0 { char pad[0x50]; In3B31E0* in; };
extern "C" bool func_003B31E0(S3B31E0* s) {
    if (D_00873474 == false) return true;
    return !(s->in->v > 0.0f);
}
