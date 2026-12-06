// EnemyOpt_Construct (SLUS_218.46, 108 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_008581D0[];
extern "C" u8 D_00858200[];
extern "C" void Enemy_Construct2(void*, s32);
extern "C" void NNOptMotionObject_Construct(void*);
extern "C" u8* EnemyOpt_Construct(u8* p0, s32 p1, s32 p2) {
    Enemy_Construct2(p0, p2);
    *(void**)(p0 + 0x1C) = D_008581D0;
    *(void**)(p0 + 0x48) = D_00858200;
    *(u32*)(p0 + 0x590) = p1;
    NNOptMotionObject_Construct(p0 + 0x5A0);
    NNOptMotionObject_Construct(p0 + 0x6F0);
    NNOptMotionObject_Construct(p0 + 0x840);
    return p0;
}
/* EnemyOpt_Construct was func_00417440 (address 0x00417440); evidence: analysis/naming/names.csv */
