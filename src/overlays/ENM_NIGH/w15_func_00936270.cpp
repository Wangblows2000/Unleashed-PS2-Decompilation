// func_00936270 (PS2ROOT/BIN/ENM_NIGH.BIN, 64 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_00936DB0(void*);
extern "C" s32 func_00936770(void*, f32);
struct W15V00936270_1 { u8 pad[0x1C]; virtual void v0(); virtual f32 v1(); };
extern "C" s32 func_00936270(u8* p0) {
    func_00936DB0(p0);
    f32 r1 = ((W15V00936270_1*)p0)->v1();
    s32 r2 = func_00936770(p0, r1);
    return r2;
}
