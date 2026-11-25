// Family template: a function returning 0 (`jr $ra; daddu $v0, $zero, $zero`), e.g. boost
// sp_counted_impl_p<T>::get_deleter(type_info const&) { return 0; } and other null/false stubs. Arguments do not
// affect the code. Owners unknown; address-based free function.
// SYMBOL: func_@SELF@
#include "common.h"
extern "C" s32 func_@SELF@() {
    return 0;
}
