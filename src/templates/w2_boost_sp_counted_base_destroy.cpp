// Family template: boost::detail::sp_counted_base::destroy() { delete this; } (boost 1.34, non-atomic). The class
// declares long use_count_, weak_count_ before its virtuals, so MW puts the vptr at 0x10; the virtual destructor is
// the first virtual (vtable +8). 0x000E8690 is slot +0x10 of the sp_counted_base vtable 0x0084A720 and is
// inherited by every sp_counted_impl_p<T> vtable of the boost_shared_ptr_new family (CONFIRMED from the vtables).
// SYMBOL: func_@SELF@
#include "common.h"
struct UnkSpCountedBase {
    long use_count_;
    long weak_count_;
    virtual ~UnkSpCountedBase();
};
extern "C" void func_@SELF@(UnkSpCountedBase* self) {
    delete self;
}
