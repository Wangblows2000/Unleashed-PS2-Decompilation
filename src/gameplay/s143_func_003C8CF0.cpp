#include "common.h"
extern "C" char D_007F2908[], D_007F2918[], D_007F2920[], D_007F2928[], D_007F2930[], D_007F2938[], D_007F2940[], D_007F2948[];
extern "C" char D_0087F7B0[];
struct Ob { char b[16]; };
extern "C" void func_000DCC90(void* o, int a);
extern "C" int func_00100740(void* o, char* s);
extern "C" void func_0010D210(char* p, int v);
extern "C" void func_000D2760(void* o, int f);
extern "C" void func_003C8CF0(int u, int b, int c, int d) {
    Ob o;
    int r = 0;
    func_000DCC90(&o, c);
    if (!func_00100740(&o, D_007F2908)) { r = 0;
    } else if (!func_00100740(&o, D_007F2918)) { r = b ? 0x30 : 6; }
    else if (!func_00100740(&o, D_007F2920)) { r = b ? 0x36 : 0xC; }
    else if (!func_00100740(&o, D_007F2928)) { r = b ? 0x3C : 0x12; }
    else if (!func_00100740(&o, D_007F2930)) { r = b ? 0x42 : 0x18; }
    else if (!func_00100740(&o, D_007F2938)) { r = b ? 0x48 : 0x1E; }
    else if (!func_00100740(&o, D_007F2940)) { r = b ? 0x4E : 0x24; }
    else if (!func_00100740(&o, D_007F2948)) { r = b ? 0x54 : 0x2A; }
    func_0010D210(D_0087F7B0, r + d);
    func_000D2760(&o, -1);
}
