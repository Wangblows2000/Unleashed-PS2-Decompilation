// Family template: boost::detail::sp_enable_shared_from_this(shared_count const&, ...) {} -- the variadic no-op
// overload (boost 1.34 shared_ptr.hpp), called by every shared_ptr<T>(new T) (boost_shared_ptr_new family, its 7th placeholder).
// MW spills the variadic argument registers $a1..$t3 to the caller-reserved area and returns.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" void func_@SELF@(const void* pn, ...) {
}
