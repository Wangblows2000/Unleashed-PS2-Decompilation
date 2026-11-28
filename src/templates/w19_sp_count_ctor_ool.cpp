// Family template: out-of-line boost::detail::shared_count(T* p) : pi_(0) { pi_ = new sp_counted_impl_p<T>(p);
// if (pi_ == 0) { sp_delete(p) (out of line func_@A1@); throw_exception(bad_alloc()) @A3@ } } with the impl
// constructor out of line (CC_@A0@, 0x20 bytes) and bad_alloc's constructor/destructor out of line (CO_@A2@_@A4@);
// returns this. Real names unknown.
// SYMBOL: __ct__11CC_@SELF@FP6UnkObj
#include "common.h"
struct UnkObj;
struct CC_@A0@ {
    u8 unk[0x20];
    CC_@A0@(UnkObj* p);
};
struct CO_@A2@_@A4@ {
    u32 unk0;
    CO_@A2@_@A4@();
    ~CO_@A2@_@A4@();
};
extern "C" void func_@A1@(UnkObj* p);
extern "C" void func_@A3@(const CO_@A2@_@A4@& e);
struct CC_@SELF@ {
    CC_@A0@* pi_;
    CC_@SELF@(UnkObj* p);
};
CC_@SELF@::CC_@SELF@(UnkObj* p) : pi_(0) {
    pi_ = new CC_@A0@(p);
    if (pi_ == 0) {
        func_@A1@(p);
        func_@A3@(CO_@A2@_@A4@());
    }
}
