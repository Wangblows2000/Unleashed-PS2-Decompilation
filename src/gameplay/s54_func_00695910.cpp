#include "common.h"
struct F { f32 v; f32 w; };
struct Mgr { char pad[0x6F8]; void* h; };
extern Mgr* D_00872CE8;
extern "C" s32 func_00298870(void* h, int k);
extern "C" void func_00298E00(void* h, s32 id, F f);
extern "C" void func_00298C50(void* h, s32 id, int f);
extern "C" void func_00695910(char* self) {
    if (*(s32*)(self + 0xE4) == -1) {
        void* h = D_00872CE8->h;
        if (h != 0) {
            F f;
            f.v = 30.0f;
            f.w = 0.0f;
            s32 id = func_00298870(h, 5);
            *(s32*)(self + 0xE4) = id;
            func_00298E00(h, id, f);
            func_00298C50(h, *(s32*)(self + 0xE4), 1);
        }
    }
}
