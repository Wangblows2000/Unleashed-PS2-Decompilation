#include "common.h"
extern "C" char D_00802BF0[];
extern "C" char D_00802BE0[];
extern "C" char D_00802C08[];
extern "C" char D_00802C00[];
extern "C" void func_002194A0(void* d, void* s, void* a, void* b, int n);
extern "C" void CSDLIB_RCPtrAbs_Construct2(void* p, int f);
extern "C" int func_00217440(void*, void*, void*);
struct Bs { Bs(void* s) { func_002194A0(this, s, D_00802BF0, D_00802BE0, 3); } };
class CSDLIB_RCPtr_CSDLIB_CScene : public Bs { public: CSDLIB_RCPtr_CSDLIB_CScene(void* s) : Bs(s) {} virtual void v0(); char pad[0x4]; };
struct N { char p[0x18]; void* key; int f; char q[0xC]; N* next; };
struct S { char p[0x2A0]; N* head; N* tail; char q[0x38]; void* sel; };
extern "C" void func_004ABBC0(S* self, void* k) {
    N* n = self->head;
    N* end = *(N**)((char*)self->tail + 0x2C);
    while (n != end) {
        if (k == n->key) {
            if (n->f >= 0) return;
            if (func_00217440(n, D_00802C08, D_00802C00) == 0) {
                CSDLIB_RCPtr_CSDLIB_CScene a(n);
                CSDLIB_RCPtrAbs_Construct2(&a, 0);
            }
            self->sel = k;
            return;
        }
        n = n->next;
    }
}
