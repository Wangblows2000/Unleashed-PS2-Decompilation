// near miss: 35/45, beql+delay lw vs original beqz+nop and nop after loop
#include "common.h"
struct ios_base;
typedef void (*event_callback)(s32, ios_base*, s32);
struct callback_entry { event_callback fn; s32 index; };
struct ios_base {
    void* vptr;
    callback_entry* callbacks;
    s32 count;
    s32 pad0C;
    void* p10;
    s32 pad14;
    void* p18;
};
extern "C" char D_0085D680[];
extern "C" void func_0067E008(void*);
extern "C" void func_000D6BF0(void*);
extern "C" ios_base* std_ios_base_Destruct(ios_base* self, s16 flag) {
    if (self) {
        self->vptr = D_0085D680;
        s32 n = self->count;
        if (n) {
            do {
                n--;
                callback_entry* e = &self->callbacks[n];
                e->fn(0, self, e->index);
            } while (n);
        }
        func_0067E008(self->p18);
        func_0067E008(self->p10);
        func_0067E008(self->callbacks);
        if (flag > 0) func_000D6BF0(self);
    }
    return self;
}
/* std_ios_base_Destruct was func_0053BA00 (address 0x0053BA00); evidence: analysis/naming/names.csv */
