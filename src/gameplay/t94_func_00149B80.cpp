#include "common.h"
class UnkVirt_00149B80 { public: virtual void v0(); virtual void v1(); virtual void v2(int); };
struct E14 { u32 type; UnkVirt_00149B80* p; };
extern "C" void func_00149B80(E14* e, int a) {
    switch (e->type) {
    case 0x0A000020: e->p->v2(a); break;
    case 0x08000040: e->p->v2(a); break;
    case 0x0A000080: e->p->v2(a); break;
    case 0x08000100: e->p->v2(a); break;
    case 0x08000200: e->p->v2(a); break;
    case 0x08000400: e->p->v2(a); break;
    case 0x08001000: e->p->v2(a); break;
    case 0x08004000: e->p->v2(a); break;
    case 0x0A008000: e->p->v2(a); break;
    }
}
