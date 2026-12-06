#include "common.h"
class UnkVirt_0014C040 { public: virtual void v0(); virtual void Release(); u32 _uiRef; };
union Val { UnkVirt_0014C040* pRefCounted; f32 fFloat; s32 nInteger; };
struct Obj {
    u32 _type; Val _unVal;
    Obj& operator=(const Obj& o) {
        u32 tOldType; Val unOldVal;
        tOldType = _type;
        unOldVal = _unVal;
        _unVal = o._unVal;
        _type = o._type;
        if (_type & 0x08000000) { _unVal.pRefCounted->_uiRef++; }
        if ((tOldType & 0x08000000) && ((--unOldVal.pRefCounted->_uiRef) <= 0)) { unOldVal.pRefCounted->Release(); }
        return *this;
    }
};
struct E_0014C040 { Obj key; Obj val; s32 next; };
struct S_0014C040 { char p0[0x20]; E_0014C040* nodes; s32 n; };
extern Obj D_00872DC0;
extern "C" void func_0013EF10(S_0014C040*, s32);
extern "C" void SQTable_vfunc03(S_0014C040* s) {
    for (s32 i = 0; i < s->n; i++) {
        s->nodes[i].val = D_00872DC0;
        s->nodes[i].key = D_00872DC0;
    }
    func_0013EF10(s, 0);
}
/* SQTable_vfunc03 was func_0014C040 (address 0x0014C040); evidence: analysis/naming/names.csv */
