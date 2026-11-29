#include "common.h"
class UnkRefBase_0014D740 { public: virtual ~UnkRefBase_0014D740(); virtual void Release() = 0; };
class UnkRef_0014D740 : public UnkRefBase_0014D740 { public: u32 _uiRef; };
union ObjVal { UnkRef_0014D740* p; f32 f; };
struct ObjPtr {
    u32 _type;
    ObjVal _unVal;
    ObjPtr& operator=(const ObjPtr& obj) {
        u32 tOldType;
        ObjVal unOldVal;
        tOldType = _type;
        unOldVal = _unVal;
        _unVal = obj._unVal;
        _type = obj._type;
        if (_type & 0x08000000) _unVal.p->_uiRef++;
        if ((tOldType & 0x08000000) && (--unOldVal.p->_uiRef) == 0) unOldVal.p->Release();
        return *this;
    }
};
extern "C" {
extern ObjPtr D_00872DC8;
extern ObjPtr D_00872DD0;
bool func_0014D300(void* vm, const ObjPtr& a, const ObjPtr& b, s32& r);
}
extern "C" bool func_0014D740(void* vm, s32 op, const ObjPtr& o1, const ObjPtr& o2, ObjPtr& res) {
    s32 r;
    if (func_0014D300(vm, o1, o2, r)) {
        switch (op) {
        case 0: res = (r > 0) ? D_00872DC8 : D_00872DD0; return true;
        case 2: res = (r >= 0) ? D_00872DC8 : D_00872DD0; return true;
        case 3: res = (r < 0) ? D_00872DC8 : D_00872DD0; return true;
        case 4: res = (r <= 0) ? D_00872DC8 : D_00872DD0; return true;
        }
    }
    return false;
}
