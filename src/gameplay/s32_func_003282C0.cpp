#include "common.h"
class CVector { public: char pad[0xC]; virtual ~CVector() {} };
struct O32 { char pad[0xC0]; char v[0xF8 - 0xC0]; char pad2[0x1B8 - 0xF8]; void* h; char pad3[0x203 - 0x1BC]; u8 f; };
extern u8 D_0087F7B0[];
extern "C" s32 func_0010D330(void*);
extern "C" s32 func_001F8160(void*);
extern "C" CVector func_001F9D00(void*);
extern "C" void func_004E6290(const CVector&);
extern "C" void func_004E6300(void);
extern "C" void func_003282C0(O32* self) {
    if (func_0010D330(D_0087F7B0)) {
        s32 v = func_001F8160(self->h);
        if (self->f != v) {
            self->f = v;
            if (self->f) {
                CVector t = func_001F9D00(self->v);
                func_004E6290(t);
            } else {
                func_004E6300();
            }
        }
    }
}
