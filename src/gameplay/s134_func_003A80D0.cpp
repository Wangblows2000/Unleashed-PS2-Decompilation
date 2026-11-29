#include "common.h"
extern "C" char D_007EFF78[];
extern "C" char D_007F0060[];
extern "C" char D_007F0070[];
extern "C" char D_007F00A0[];
extern "C" char D_007F00B0[];
extern "C" char D_007F00C0[];
extern "C" char D_007F0160[];
extern "C" char D_007F0170[];
extern "C" char D_007F0180[];
extern "C" char D_007F04F8[];
extern "C" char D_007F0678[];
extern "C" char D_007F0688[];
extern "C" char D_007F06E0[];
extern "C" char D_007F06F0[];
extern "C" char D_007F0720[];
extern "C" char D_007F0780[];
extern "C" char D_007F0790[];
extern "C" char D_007F07A0[];
extern "C" char D_007F07B0[];
extern "C" char D_007F07B8[];
extern "C" char D_007F07C8[];
extern "C" char D_007F07D8[];
extern "C" int D_0087F7B0[6];
extern "C" int func_0010D330(void* a);
extern "C" void func_002191E0(void* o, char* n, f32 a, f32 b, f32 c, f32 d);
extern "C" void func_003A80D0(char* self, f32 t) {
    if (func_0010D330(D_0087F7B0)) {
        char* a[6] = {D_007F0070, D_007F0060, D_007F00A0, D_007F00B0, D_007F0780, 0};
        for (int i = 0; a[i]; i++) func_002191E0(self + 0x854, a[i], 1.0f, 1.0f, 1.0f, t);
    } else if (D_0087F7B0[5] == 0 || D_0087F7B0[0] == 0x58) {
        char* b[8] = {D_007F0790, D_007F06E0, D_007F06F0, D_007F0678, D_007F07A0, D_007EFF78, D_007F07B0, 0};
        for (int i = 0; b[i]; i++) func_002191E0(*(void**)(self + 0x86C), b[i], 1.0f, 1.0f, 1.0f, t);
        char* c[5] = {D_007F0180, D_007F0160, D_007F0170, D_007F0720, 0};
        for (int i = 0; c[i]; i++) func_002191E0(*(void**)(self + 0x870), c[i], 1.0f, 1.0f, 1.0f, t);
    } else {
        char* d[8] = {D_007F00C0, D_007F04F8, D_007F07B8, D_007F06F0, D_007F0688, D_007F07C8, D_007F07D8, 0};
        for (int i = 0; d[i]; i++) func_002191E0(*(void**)(self + 0x86C), d[i], 1.0f, 1.0f, 1.0f, t);
    }
}
