// ActionDispScheduler_Construct (SLUS_218.46, 104 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0084AD10[];
extern "C" u32 D_00872CAC;
extern "C" void func_000E0C30(void*);
extern "C" s32 TObjCamera_Create(s32, s32);
struct W15V000FCAF0_2 { virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual s32 v10(); };
extern "C" u8* ActionDispScheduler_Construct(u8* p0) {
    *(void**)(p0 + 0xD4) = D_0084AD10;
    func_000E0C30(p0 + 0x10);
    func_000E0C30(p0 + 0x70);
    s32 r2 = ((W15V000FCAF0_2*)D_00872CAC)->v10();
    s32 r3 = TObjCamera_Create(0, r2);
    *(u32*)p0 = r3;
    *(u8*)(p0 + 0xD0) = 0;
    return p0;
}
/* ActionDispScheduler_Construct was func_000FCAF0 (address 0x000FCAF0); evidence: analysis/naming/names.csv */
