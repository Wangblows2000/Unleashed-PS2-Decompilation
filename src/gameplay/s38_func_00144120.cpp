#include "common.h"
extern "C" void func_00149B80(void* p, void* v);
extern "C" void func_00149EA0(void* p, void* t);
extern "C" void func_00149E70(void* v, void* t);
struct T38a {
    int p0; u32 flags; char pad[0x10]; u8* a18; u32 n1c; char pad2[4]; u8* a24; u32 n28; char pad3[0x54]; u8* p80;
};
extern "C" void SQVM_vfunc02(T38a* t, void* v) {
    if (!(t->flags & 0x80000000)) {
        t->flags |= 0x80000000;
        func_00149B80((u8*)t + 0x40, v);
        func_00149B80((u8*)t + 0x48, v);
        func_00149B80((u8*)t + 0x50, v);
        func_00149B80((u8*)t + 0x38, v);
        func_00149B80((u8*)t + 0x58, v);
        for (u32 i = 0; i < t->n1c; i++) func_00149B80(t->a18 + i * 8, v);
        for (u32 i = 0; i < t->n28; i++) func_00149B80(t->a24 + i * 8, v);
        func_00149EA0(t->p80 + 0x3C, t);
        func_00149E70(v, t);
    }
}
/* SQVM_vfunc02 was func_00144120 (address 0x00144120); evidence: analysis/naming/names.csv */
