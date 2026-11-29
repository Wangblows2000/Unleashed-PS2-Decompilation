#include "common.h"
extern "C" void func_004F6A50(f32 a, f32 b);
extern "C" void func_0028DEC0(void* p);
extern "C" void func_0028F210(void* p);
extern "C" void func_0027F7D0(void* p);
extern "C" void func_0027FEC0(f32 a);
extern "C" void func_000D0230(void* p);
extern "C" void func_000D02D0();
extern "C" void func_00539F80(void* p, void* a, void* b);
extern "C" void func_00222A80(void* p, bool a);
extern "C" s32 D_0087C324[];
extern "C" s32 D_0087C328[];
extern "C" u8 D_00880CE0[];
extern "C" u8 D_00880D00[];
extern "C" u8 D_00880D18[];
extern "C" char D_00874500[];
extern "C" char D_00872C04;
extern "C" char* D_00872C08;
extern "C" char D_00873084;
extern "C" void func_00222990(char* s) {
    func_004F6A50((f32)D_0087C324[0], (f32)D_0087C328[0]);
    *s = 0;
    func_0028DEC0(&D_00873084);
    func_0028F210(D_00880CE0);
    func_0027F7D0(D_00880D00);
    func_0027FEC0(-1.0f);
    if (!D_00872C08) {
        if (!D_00872C04) {
            func_000D0230(D_00874500);
            func_00539F80(D_00874500, (void*)func_000D02D0, D_00880D18);
            D_00872C04 = 1;
        }
        D_00872C08 = D_00874500;
    }
    func_00222A80(s, D_00872C08[8] == 1);
}
