// Family template: out-of-line boost::shared_ptr<T>::shared_ptr(T* p) : px(p), pn(p) { sp_enable_shared_from_this(
// pn, p, p); } where the shared_count(p) constructor is also out of line (CC_@A0@); returns this.
// SYMBOL: __ct__11CC_@SELF@FP6UnkObj
#include "common.h"
struct UnkObj;
struct CC_@A0@ {
    void* pi_;
    CC_@A0@(UnkObj* p);
};
extern "C" void func_@A1@(void* pn, UnkObj* p, UnkObj* q);
struct CC_@SELF@ {
    UnkObj* px;
    CC_@A0@ pn;
    CC_@SELF@(UnkObj* p);
};
CC_@SELF@::CC_@SELF@(UnkObj* p) : px(p), pn(p) {
    func_@A1@(&pn, p, p);
}
