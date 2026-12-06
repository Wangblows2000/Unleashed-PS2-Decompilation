// CSonicPosturePluginForwardAutoRunQuickStep_Construct (SLUS_218.46, 116 bytes): straight-line function reconstructed from the original instruction sequence by a small
// generator (w15 autodc: calls, stores, loads and returns in program order). Parameter and field types are
// inferred from register use only (u8* for bases, s32 for integers, f32 for float registers); names and
// roles UNKNOWN.
#include "common.h"
extern "C" u8 D_0084C900[];
extern "C" u8 D_0084C8E0[];
extern "C" u8 D_0085A770[];
extern "C" u8 D_0084A2C0[];
extern "C" void func_00168BD0(void*);
extern "C" void func_001F94C0(void*);
extern "C" u8* CSonicPosturePluginForwardAutoRunQuickStep_Construct(u8* p0) {
    func_00168BD0(p0);
    *(void**)p0 = D_0084C900;
    *(void**)p0 = D_0084C8E0;
    *(void**)p0 = D_0085A770;
    *(void**)(p0 + 0x2C) = D_0084A2C0;
    func_001F94C0(p0 + 0x20);
    *(void**)(p0 + 0x4C) = D_0084A2C0;
    func_001F94C0(p0 + 0x40);
    return p0;
}
/* CSonicPosturePluginForwardAutoRunQuickStep_Construct was func_00482E00 (address 0x00482E00); evidence: analysis/naming/names.csv */
