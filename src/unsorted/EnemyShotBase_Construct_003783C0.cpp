// EnemyShotBase_Construct (SLUS_218.46, 192 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_00855050[];
extern "C" u8 D_00855080[];
extern "C" u8 D_0084A2C0[];
extern "C" void Enemy_Construct2(void*, s32, f32, f32);
extern "C" void func_001F94C0(void*);
extern "C" void func_0067ECC8(void*, s32, s32);
extern "C" u8* EnemyShotBase_Construct(u8* p0) {
    Enemy_Construct2(p0, 0, 0.0f, 0.0f);
    *(void**)(p0 + 0x1C) = D_00855050;
    *(void**)(p0 + 0x48) = D_00855080;
    *(u32*)(p0 + 0x598) = 0;
    *(u32*)(p0 + 0x59C) = 0;
    *(void**)(p0 + 0x5AC) = D_0084A2C0;
    func_001F94C0(p0 + 0x5A0);
    *(void**)(p0 + 0x5BC) = D_0084A2C0;
    func_001F94C0(p0 + 0x5B0);
    *(void**)(p0 + 0x5CC) = D_0084A2C0;
    func_001F94C0(p0 + 0x5C0);
    *(void**)(p0 + 0x5DC) = D_0084A2C0;
    func_001F94C0(p0 + 0x5D0);
    *(u32*)(p0 + 0x5E0) = 0;
    *(u32*)(p0 + 0x5E4) = 0;
    *(u32*)(p0 + 0x5E8) = -1;
    func_0067ECC8(p0 + 0x5EC, -1, 0x80);
    return p0;
}
/* EnemyShotBase_Construct was func_003783C0 (address 0x003783C0); evidence: analysis/naming/names.csv */
