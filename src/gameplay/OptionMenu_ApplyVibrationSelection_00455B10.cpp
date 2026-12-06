#include "common.h"
struct S135E { s32 a; f32 b; };
struct S135Obj { char pad[0x17C]; s32 f17C; };
extern "C" char D_007FB978[];
extern void* D_00872CC0;
extern s8 D_00872C34;
extern u8 D_00874C40[];
extern u8 D_00897C70[];
extern "C" void func_00681230(void*, void*, s32);
extern "C" void* func_0047D8A0();
extern "C" s32 func_0047DB40(void*);
extern "C" void func_0047DB50(void*, s32);
extern "C" void func_00455F30(void*, void*, s32);
extern "C" void func_000E1670(void*);
extern "C" void func_000E16E0();
extern "C" void func_00539F80(void*, void*, void*);
extern "C" void func_000E1F00(void*, s32, void*, s32);
extern "C" void OptionMenu_ApplyVibrationSelection(S135Obj* self) {
    u32 j;
    u8 b;
    if (self->f17C >= 0) {
        switch (self->f17C) {
        case 0: {
            func_0047DB50(func_0047D8A0(), 1);
            S135E t[5] = {{1, 0.2f}, {0, 0.5f}, {1, 0.2f}, {0, 0.5f}, {1, 0.2f}};
            if (!D_00872CC0) {
                if (!D_00872C34) {
                    func_000E1670(D_00874C40);
                    func_00539F80(D_00874C40, (void*)func_000E16E0, D_00897C70);
                    D_00872C34 = 1;
                }
                D_00872CC0 = D_00874C40;
            }
            func_000E1F00(D_00872CC0, 0, t, 5);
            break;
        }
        case 1:
            func_0047DB50(func_0047D8A0(), 0);
            break;
        }
        b = !(bool)func_0047DB40(func_0047D8A0());
        for (j = 0; j < 2; j++) {
            char buf2[0x20];
            func_00681230(buf2, D_007FB978, j + 1);
            if (j == b) {
                func_00455F30(self, buf2, 1);
            } else {
                func_00455F30(self, buf2, 0);
            }
        }
    }
}
/* OptionMenu_ApplyVibrationSelection was func_00455B10 (address 0x00455B10); evidence: analysis/naming/names.csv */
