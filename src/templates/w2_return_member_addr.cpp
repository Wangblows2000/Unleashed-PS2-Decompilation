// Family template: a member function returning the address of a member at offset @N0@ (e.g. MSL containers'
// accessors of a compressed-pair/allocator or header member: the map erase at 0x000FC2A0 calls 0x000FC630, which
// returns this + 4). The owning classes are unknown; a padded placeholder struct reproduces the offset.
// SYMBOL: func_@SELF@
#include "common.h"
struct UnkMemberAt {
    u8 unk0[@N0@];
    u32 unk;
};
extern "C" u32* func_@SELF@(UnkMemberAt* self) {
    return &self->unk;
}
