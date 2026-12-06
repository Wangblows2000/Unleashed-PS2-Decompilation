/* w17: ENM_NIGH 0x00908C80, 140 bytes. Clear a pointer member, fill a stack parameter block (kind 6, a value from a virtual call, a member copy, 0 and 0.5), allocate and construct an object from it, store it at +0xC60 and start it; roles TENTATIVE. */
#include "common.h"
struct W17Blk { s32 kind; u8 pad[0x4C]; s32 a; s32 b; f32 c; u8 pad2[4]; };
extern "C" void func_003BF830(void* p);
extern "C" void func_001FA490(void* p, s32 v);
extern "C" void* func_000D6BD0(s32 n);
extern "C" void* EnemyGenerator_Construct(void* p, void* b);
extern "C" void func_003BFAC0(void* p);
struct W17Obj { u8 pad[0x1C]; virtual s32 f0(); virtual s32 f1(); virtual s32 f2(); virtual s32 f3(); virtual s32 f4(); virtual s32 f5(); virtual s32 f6(); virtual s32 f7(); virtual s32 f8(); virtual s32 f9(); virtual s32 f10(); virtual s32 f11(); virtual s32 f12(); virtual s32 f13(); virtual s32 f14(); virtual s32 f15(); virtual s32 f16(); virtual s32 f17(); virtual s32 f18(); virtual s32 f19(); virtual s32 f20(); virtual s32 f21(); virtual s32 f22(); virtual s32 f23(); virtual s32 f24(); };
extern "C" void func_00908C80(u8* self) {
    *(void**)(self + 0xC60) = 0;
    W17Blk blk;
    func_003BF830(&blk);
    blk.kind = 6;
    func_001FA490((u8*)&blk + 0x10, ((W17Obj*)self)->f24());
    blk.a = *(s32*)(self + 0x9E4);
    blk.c = 0.5f;
    blk.b = 0;
    void* p = func_000D6BD0(0x2A0);
    if (p) p = EnemyGenerator_Construct(p, &blk);
    *(void**)(self + 0xC60) = p;
    func_003BFAC0(p);
}
