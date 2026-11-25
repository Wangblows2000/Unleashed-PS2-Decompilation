// Family template: return the address of the value at offset @N0@ inside the node an iterator points to
// (`return &node->value;` -> lw/addiu), e.g. map/list iterator operator->() / operator*(). Owners unknown.
// SYMBOL: func_@SELF@
#include "common.h"
struct UnkNodeIter {
    u8* node;
};
extern "C" void* func_@SELF@(UnkNodeIter* self) {
    return self->node + @N0@;
}
