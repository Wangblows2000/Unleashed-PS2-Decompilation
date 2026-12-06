// EnmMoleCannonBullet_vfunc05_ENM_DAY (PS2ROOT/BIN/ENM_DAY.BIN, 124 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" void func_00388EE0(void*);
extern "C" void func_000D9530(void*);
extern "C" void func_001FA490(void*, s32);
extern "C" void func_001FA090(void*, f32, f32, f32);
extern "C" s32 func_000D9580(void*, void*, s32, s32);
struct W15V008EF7A0_2 { u8 pad[0x1C]; virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3(); virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7(); virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19(); virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual s32 v24(); };
extern "C" s32 EnmMoleCannonBullet_vfunc05_ENM_DAY(u8* p0) {
    u32 l20[16];
    func_00388EE0(p0 + 0x6B0);
    func_000D9530(p0 + 0x4B0);
    s32 r2 = ((W15V008EF7A0_2*)p0)->v24();
    func_001FA490((u8*)&l20, r2);
    func_001FA090((u8*)&l20, 1.0f, 1.0f, 1.0f);
    s32 r5 = func_000D9580((u8*)&l20, p0 + 0x370, 0x80000000, 0);
    return r5;
}
