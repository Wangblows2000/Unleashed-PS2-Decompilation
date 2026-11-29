#include "common.h"
extern "C" f32 D_00872F28;
extern "C" s32 D_00871084;
extern "C" s32 D_00871088;
struct CO_000DCC90_000D2760 { char pad[0xC]; CO_000DCC90_000D2760(s32); ~CO_000DCC90_000D2760(); };
extern "C" s32 func_00184920(char*);
extern "C" s32 func_001D8A80(char*, s32);
extern "C" s32 func_00167510(void*, void**, f32*, s32);
extern "C" f32 func_00167660(void*);
extern "C" f32 func_00184230(char*);
extern "C" void func_0016E760(char*, CO_000DCC90_000D2760*);
extern "C" s32 func_001D8990(char* self, s32 a) {
    if (!func_00184920(self)) {
        if (func_001D8A80(self, a)) {
            void* p;
            f32 q;
            f32 f;
            if (func_00167510(*(void**)(self + 0x114), &p, &q, 0xA5)) {
                f = q * func_00167660(p);
            } else {
                f = D_00872F28;
            }
            if (func_00184230(self) < f) {
                CO_000DCC90_000D2760 t(D_00871088);
                func_0016E760(self, &t);
            } else {
                CO_000DCC90_000D2760 t(D_00871084);
                func_0016E760(self, &t);
            }
            return 1;
        }
    }
    return 0;
}
