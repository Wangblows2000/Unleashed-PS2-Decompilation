/*
 * __ct__10CRigidBodyFv -- SLUS_218.46, 0x00214780, 80 bytes. Generated constructor-chain reconstruction: out-of-line base constructor 0x001EF8A0, 1 vtable store(s) at +0x0, 7 zeroed member(s).
 * Class names are placeholders (C_<vtable address>, CC_<out-of-line constructor address>); member names unknown.
 */
#include "common.h"
struct CC_CEntityUnit {
    CC_CEntityUnit();
    virtual ~CC_CEntityUnit();
};
struct CRigidBody : CC_CEntityUnit {
    u8 padB0[0xAC];
    u32 unkB0;
    u32 unkB4;
    u32 unkB8;
    u32 unkBC;
    u32 unkC0;
    u32 unkC4;
    u32 unkC8;
    CRigidBody();
    virtual ~CRigidBody();
};
CRigidBody::CRigidBody() : unkB0(0), unkB4(0), unkB8(0), unkBC(0), unkC0(0), unkC4(0), unkC8(0) {}
