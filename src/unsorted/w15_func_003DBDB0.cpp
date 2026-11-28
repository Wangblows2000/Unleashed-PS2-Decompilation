// func_003DBDB0 (SLUS_218.46, 128 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_007F4618[];
extern "C" void func_00681230(void*, void*);
extern "C" u8* func_003DBDB0(u8* p0) {
    func_00681230(p0, D_007F4618);
    func_00681230(p0 + 0x20, D_007F4618);
    func_00681230(p0 + 0x40, D_007F4618);
    func_00681230(p0 + 0x60, D_007F4618);
    func_00681230(p0 + 0x80, D_007F4618);
    func_00681230(p0 + 0xA0, D_007F4618);
    return p0;
}
