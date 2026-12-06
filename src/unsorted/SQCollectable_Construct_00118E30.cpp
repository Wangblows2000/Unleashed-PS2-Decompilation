/*
 * __ct__13SQCollectableFv -- SLUS_218.46, 0x00118E30, 40 bytes. Generated constructor-chain reconstruction: inline root, 2 vtable store(s) at +0x0, 2 zeroed member(s).
 * Class names are placeholders (C_<vtable address>, CC_<out-of-line constructor address>); member names unknown.
 */
#include "common.h"
struct SQRefCounted {
    SQRefCounted() : unk4(0), unk8(0) {}
    virtual ~SQRefCounted();
    u32 unk4;
    u32 unk8;
};
struct SQCollectable : SQRefCounted {
    SQCollectable();
    virtual ~SQCollectable();
};
SQCollectable::SQCollectable() {}
