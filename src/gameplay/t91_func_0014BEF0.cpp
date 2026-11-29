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
inline u32 HashObj(const OP& k) {
    switch (k.type) {
    case OT_STRING: return k.val.str->hash;
    case OT_FLOAT: return (u32)(s32)k.val.f;
    case OT_BOOL: case OT_INTEGER: return (u32)k.val.i;
    default: return (u32)(k.val.i >> 3);
    }
}
struct Node { OP val; OP key; Node* next; };
struct Table {
    char pad[0x20];
    Node* nodes;
    s32 num;
    Node* Get(const OP& key, u32 hash) {
        Node* n = &nodes[hash];
        do {
            if (n->key.val.i == key.val.i && n->key.type == key.type) return n;
        } while ((n = n->next));
        return 0;
    }
};
extern "C" bool func_0014BEF0(Table* t, const OP& key, const OP& val) {
    Node* n = t->Get(key, HashObj(key) & (t->num - 1));
    if (n) {
        n->val = val;
        return true;
    }
    return false;
}
