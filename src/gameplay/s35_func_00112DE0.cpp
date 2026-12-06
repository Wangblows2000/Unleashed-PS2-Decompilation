#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" void* func_000D6BD0(unsigned int n);
extern "C" char* CStageChip_Construct(void* t, int a1, int a2, int a3, int a4, int a5, int a6);
extern "C" void func_001F94C0(void* v);
extern "C" void func_00112FF0(void* o, void* v, f32* out);
extern "C" void func_001F3510(int a, void* o, void* v, f32 f);
extern "C" char* func_00112DE0(int a0, char* a1, int a2, int a3, int a4, int a5) {
    if (*(s32*)(a1 + 0x18) <= 0x10) return 0;
    char* o = (char*)func_000D6BD0(0x1A0);
    if (o) o = CStageChip_Construct(o, a0, (int)a1, a2, a3, a4, a5);
    if (o) {
        C_0084A2C0 v;
        f32 out[1];
        func_001F94C0(&v);
        func_00112FF0(o, &v, out);
        func_001F3510(a0, o, &v, out[0]);
    }
    return o;
}
