#include "common.h"
extern "C" void func_00149B80(void* p, void* v);
extern "C" void func_00149EA0(void* p, void* t);
extern "C" void func_00149E70(void* v, void* t);
struct T38d {
    int p0; u32 flags; char pad[0xC]; u8* p14; char pad2[0x8]; u8* a20; u32 n24; char pad3[4]; u8* a2c; u32 n30;
};
extern "C" void SQGenerator_vfunc02(T38d* t, void* v) {
    if (!(t->flags & 0x80000000)) {
        t->flags |= 0x80000000;
        for (u32 i = 0; i < t->n24; i++) func_00149B80(t->a20 + i * 8, v);
        for (u32 i = 0; i < t->n30; i++) func_00149B80(t->a2c + i * 8, v);
        func_00149B80((u8*)t + 0x18, v);
        func_00149EA0(t->p14 + 0x3C, t);
        func_00149E70(v, t);
    }
}
/* SQGenerator_vfunc02 was func_001445C0 (address 0x001445C0); evidence: analysis/naming/names.csv */
