// Family template: pre-increment of a linked-node iterator: `node = node->link (offset @N0@); return *this;`
// (e.g. MSL list iterator operator++()). Owners unknown; members addressed by offset.
// SYMBOL: func_@SELF@
#include "common.h"
struct UnkLinkIter {
    u8* node;
};
extern "C" UnkLinkIter* func_@SELF@(UnkLinkIter* self) {
    self->node = *(u8**)(self->node + @N0@);
    return self;
}
