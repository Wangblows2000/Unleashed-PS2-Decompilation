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
    SQObjectPtr(s32 n) { _type = 0x05000002; _unVal.nInteger = n; }
    ~SQObjectPtr() {
        if ((_type & 0x08000000) && (--_unVal.pRefCounted->_uiRef) == 0) _unVal.pRefCounted->Release();
    }
};
extern "C" void* func_0013EAD0(u32 n);
extern "C" void* func_0010B540(u32 n, void* p);
class CC_SQTable {
public:
    char pad[0x14];
    void* _sharedstate;
    CC_SQTable* _delegate;
    char pad1C[8];
    s32 _numofnodes;
    s32 _usednodes;
    CC_SQTable(void* ss, s32 n);
    void* operator new(unsigned int n, void* p) { return func_0010B540(n, p); }
};
extern "C" s32 func_0014BD40(CC_SQTable* t, bool w, const SQObjectPtr& refpos, SQObjectPtr& k, SQObjectPtr& v);
extern "C" void func_0014B7D0(CC_SQTable* t, const SQObjectPtr& k, const SQObjectPtr& v);
extern "C" void func_0013EF10(CC_SQTable* t, CC_SQTable* d);
static inline CC_SQTable* Create(void* ss, s32 n) {
    CC_SQTable* nt = (CC_SQTable*)func_0013EAD0(sizeof(CC_SQTable));
    new (nt) CC_SQTable(ss, n);
    nt->_delegate = 0;
    return nt;
}
extern "C" CC_SQTable* func_0014B490(CC_SQTable* self) {
    CC_SQTable* nt = Create(self->_sharedstate, self->_numofnodes);
    s32 ridx = 0;
    SQObjectPtr key, val;
    while ((ridx = func_0014BD40(self, true, ridx, key, val)) != -1) {
        func_0014B7D0(nt, key, val);
    }
    func_0013EF10(nt, self->_delegate);
    return nt;
}
