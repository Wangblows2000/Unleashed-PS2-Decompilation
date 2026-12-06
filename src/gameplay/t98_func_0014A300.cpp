#include "common.h"
class SQRefCounted {
public:
    virtual ~SQRefCounted();
    virtual void Release();
    u32 _uiRef;
};
union SQObjectValue { SQRefCounted* pRefCounted; s32 nInteger; f32 fFloat; };
struct SQObjectPtr {
    u32 _type;
    SQObjectValue _unVal;
    SQObjectPtr() { _type = 0x01000001; _unVal.pRefCounted = 0; }
    ~SQObjectPtr() {
        if ((_type & 0x08000000) && (--_unVal.pRefCounted->_uiRef) == 0) _unVal.pRefCounted->Release();
    }
    SQObjectPtr& operator=(const SQObjectPtr& obj) {
        u32 tOldType = _type;
        SQObjectValue unOldVal = _unVal;
        _unVal = obj._unVal;
        _type = obj._type;
        if (_type & 0x08000000) _unVal.pRefCounted->_uiRef++;
        if ((tOldType & 0x08000000) && (--unOldVal.pRefCounted->_uiRef) == 0) unOldVal.pRefCounted->Release();
        return *this;
    }
};
class SQString { public: char pad[0x18]; u32 _hash; };
struct Node { SQObjectPtr key; s32 v8; s32 vC; };
struct Tbl { u32 n; char pad4[4]; Node* nodes; char padC[4]; void* mem; };
extern SQObjectPtr D_00872DC0;
extern "C" void func_0014A8D0(Tbl*);
extern "C" Node* func_0014A490(Tbl*, u32, SQObjectPtr*);
extern "C" void __dla__FPv_thunk(void*, u32);
inline u32 HashObj(const SQObjectPtr& key) {
    switch (key._type) {
    case 0x08000010: return ((SQString*)key._unVal.pRefCounted)->_hash;
    case 0x05000004: return (u32)(s32)key._unVal.fFloat;
    case 0x01000008: case 0x05000002: return (u32)key._unVal.nInteger;
    default: return (u32)((s32)key._unVal.pRefCounted >> 3);
    }
}
extern "C" void func_0014A300(Tbl* t) {
    void* old = t->mem;
    Node* n = t->nodes;
    u32 cnt = t->n;
    func_0014A8D0(t);
    for (u32 i = 0; i < cnt; i++) {
        if (n->key._type != 0x01000001) {
            Node* d = func_0014A490(t, HashObj(n->key) & (t->n - 1), &n->key);
            d->v8 = n->v8;
            n->key = D_00872DC0;
        }
        n++;
    }
    __dla__FPv_thunk(old, cnt * 4 + cnt * sizeof(Node));
}
