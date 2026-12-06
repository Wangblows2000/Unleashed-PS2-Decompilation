#include "common.h"
extern "C" void func_0022A3A0(void* p);
extern "C" u8 D_008505D8[];
struct Src { int a; long* rc; };
extern "C" char* PathAnimation_Entity_Construct(char* self, Src* s) {
    *(void**)self = D_008505D8;
    func_0022A3A0(self + 4);
    *(int*)(self + 0x10) = s->a;
    long* r = s->rc;
    *(long**)(self + 0x14) = r;
    if (r) *r += 1;
    return self;
}
/* PathAnimation_Entity_Construct was func_00229F40 (address 0x00229F40); evidence: analysis/naming/names.csv */
