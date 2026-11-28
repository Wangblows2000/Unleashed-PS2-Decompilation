#include "common.h"
struct CD_000FD0C0 { u32 unk0[5]; s32 unk14; u32 unk18[6]; ~CD_000FD0C0(); CD_000FD0C0(const CD_000FD0C0&); CD_000FD0C0(); };
struct G { u8 unk0[0x110]; s32 unk110; };
struct O { u8 unk0[0x9D8]; s32 unk9D8; };
extern G* D_008732BC;
extern "C" void* func_001F7D60(s32);
extern "C" void* func_000FDA10(void*, s32);
extern "C" CD_000FD0C0 func_000FE1A0(void*);
extern "C" void func_002EFD30(G*, s32);
extern "C" void func_009866D0(O* s) {
    CD_000FD0C0 t = func_000FE1A0(func_000FDA10(func_000FDA10(func_001F7D60(0x2D), 4), 2));
    func_002EFD30(D_008732BC, t.unk14);
    s->unk9D8 = D_008732BC->unk110;
}
