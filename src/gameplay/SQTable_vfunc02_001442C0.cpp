#include "common.h"

struct SQObj { s32 type; void* p; };
struct SQNode { SQObj val; SQObj key; SQNode* next; };

class SQDelegate {
public:
    virtual void v0();
    virtual void v1();
    virtual void Mark(void* chain);
};

struct SQSS { char pad[0x3C]; void* gc_chain; };

struct SQTab {
    void* vptr;
    u32 uiRef;
    char pad8[0xC];
    SQSS* ss;
    SQDelegate* delegate;
    char pad1C[4];
    SQNode* nodes;
    s32 numofnodes;
};

extern "C" void func_00149B80(SQObj* o, void* chain);
extern "C" void func_00149E70(void* chain, SQTab* t);
extern "C" void func_00149EA0(void* chain, SQTab* t);

extern "C" void SQTable_vfunc02(SQTab* t, void* chain)
{
    if (!(t->uiRef & 0x80000000)) {
        t->uiRef |= 0x80000000;
        if (t->delegate) t->delegate->Mark(chain);
        s32 len = t->numofnodes;
        for (s32 i = 0; i < len; i++) {
            func_00149B80(&t->nodes[i].key, chain);
            func_00149B80(&t->nodes[i].val, chain);
        }
        func_00149EA0(&t->ss->gc_chain, t);
        func_00149E70(chain, t);
    }
}
/* SQTable_vfunc02 was func_001442C0 (address 0x001442C0); evidence: analysis/naming/names.csv */
