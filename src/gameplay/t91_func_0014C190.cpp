#include "common.h"
class RCB { public: virtual ~RCB(); virtual void Release() = 0; };
class RC : public RCB { public: u32 ref; };
struct Str { char pad[0x18]; u32 hash; };
union OV { RC* rc; Str* str; s32 i; f32 f; };
enum { OT_INTEGER = 0x05000002, OT_FLOAT = 0x05000004, OT_BOOL = 0x01000008, OT_STRING = 0x08000010 };
struct OP {
    s32 type;
    OV val;
    OP& operator=(const OP& o) {
        s32 ot;
        OV ov;
        ot = type;
        ov = val;
        val = o.val;
        type = o.type;
        if (type & 0x08000000) val.rc->ref++;
        if ((ot & 0x08000000) && (--ov.rc->ref) == 0) ov.rc->Release();
        return *this;
    }
};
struct Node { OP val; OP key; Node* next; };
struct Table {
    char pad[0x20];
    Node* nodes;
    s32 num;
    s32 used;
};
extern "C" OP D_00872DC0;
extern "C" void func_0014B130(Table* t, bool b);
extern "C" void func_0014C190(Table* t) {
    for (s32 i = 0; i < t->num; i++) {
        t->nodes[i].key = D_00872DC0;
        t->nodes[i].val = D_00872DC0;
    }
    t->used = 0;
    func_0014B130(t, true);
}
