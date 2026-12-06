#include "common.h"
class C_0084A2C0 { public: char pad[0xC]; virtual ~C_0084A2C0() {} };
extern "C" C_0084A2C0 func_000DB420(void* a, void* b);
struct S25Sl { u8 on; char pad[3]; s32 n; };
extern "C" void CNNExtractMotion_vfunc03(S25Sl* o, s32 which) {
    if (o->on) {
        if (o->n > 0) {
            char* s;
            switch (which) {
            case 0: s = (char*)o + 0x40; break;
            case 1: s = (char*)o + 0x80; break;
            }
            func_000DB420(s + 0x10, s + 0x20);
            *s = 0;
        }
    }
}
/* CNNExtractMotion_vfunc03 was func_00290430 (address 0x00290430); evidence: analysis/naming/names.csv */
