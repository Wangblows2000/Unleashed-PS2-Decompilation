#include "common.h"
class UnkVirt_00360DC0 { public: virtual void v0(); virtual const s32* v1(); };
struct Node { char pad[0x18]; UnkVirt_00360DC0* obj; };
struct It { Node* n; It(const It& o) : n(o.n) {} };
struct CO_000DCC90_000D2760 { char pad[0xC]; CO_000DCC90_000D2760(void*); ~CO_000DCC90_000D2760(); };
struct S { char pad[0x38]; char map[4]; char hdr[0x2C]; s32 f68, f6C, f70; };
extern "C" char D_007EAD70[];
extern "C" const s32 D_007A6000;
extern "C" s32 D_007AE870[];
extern "C" char* func_00164070();
extern "C" void func_00183660(char*);
extern "C" It func_00176AD0(void*, CO_000DCC90_000D2760*);
extern "C" s32 func_00681890(s32, s32);
extern "C" bool func_00176A80(UnkVirt_00360DC0**);
extern "C" void func_001856D0(char*, s32);
extern "C" void func_00360DC0(S* self) {
    bool b;
    char* h = func_00164070();
    func_00183660(h);
    b = false;
    {
        CO_000DCC90_000D2760 t(D_007EAD70);
        It it = func_00176AD0(self->map, &t);
        if (it.n != (Node*)self->hdr) {
            UnkVirt_00360DC0* o = it.n->obj;
            const s32* p = o ? o->v1() : &D_007A6000;
            if (!func_00681890(*p, D_007AE870[0])) {
                b = func_00176A80(&it.n->obj);
            }
        }
    }
    if (b) func_001856D0(h, 15);
    self->f68 = 0;
    self->f6C = 0;
    self->f70 = 0;
}
