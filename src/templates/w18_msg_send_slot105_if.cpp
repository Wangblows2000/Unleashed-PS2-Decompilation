// Family template: r = func_@A0@(D_@A1@, 0, 0); if (r) { C_@A2@ t(byte arg); r->vslot105(&t); } with a temporary
// message object (class C_@A2@ derived from C_@A3@, byte at +0x10, vptr at +0xC); the inlined destructor restores the base
// vptr. Same idiom as the MORAY func_009862B0 (slot 150). Names UNKNOWN.
// SYMBOL: func_@SELF@
#include "common.h"
#ifndef DEF_W18_R105
#define DEF_W18_R105
#include "common.h"
struct R_W18 {
    u8 unk0[0x1C];
    virtual void v0();
    virtual void v1();
    virtual void v2();
    virtual void v3();
    virtual void v4();
    virtual void v5();
    virtual void v6();
    virtual void v7();
    virtual void v8();
    virtual void v9();
    virtual void v10();
    virtual void v11();
    virtual void v12();
    virtual void v13();
    virtual void v14();
    virtual void v15();
    virtual void v16();
    virtual void v17();
    virtual void v18();
    virtual void v19();
    virtual void v20();
    virtual void v21();
    virtual void v22();
    virtual void v23();
    virtual void v24();
    virtual void v25();
    virtual void v26();
    virtual void v27();
    virtual void v28();
    virtual void v29();
    virtual void v30();
    virtual void v31();
    virtual void v32();
    virtual void v33();
    virtual void v34();
    virtual void v35();
    virtual void v36();
    virtual void v37();
    virtual void v38();
    virtual void v39();
    virtual void v40();
    virtual void v41();
    virtual void v42();
    virtual void v43();
    virtual void v44();
    virtual void v45();
    virtual void v46();
    virtual void v47();
    virtual void v48();
    virtual void v49();
    virtual void v50();
    virtual void v51();
    virtual void v52();
    virtual void v53();
    virtual void v54();
    virtual void v55();
    virtual void v56();
    virtual void v57();
    virtual void v58();
    virtual void v59();
    virtual void v60();
    virtual void v61();
    virtual void v62();
    virtual void v63();
    virtual void v64();
    virtual void v65();
    virtual void v66();
    virtual void v67();
    virtual void v68();
    virtual void v69();
    virtual void v70();
    virtual void v71();
    virtual void v72();
    virtual void v73();
    virtual void v74();
    virtual void v75();
    virtual void v76();
    virtual void v77();
    virtual void v78();
    virtual void v79();
    virtual void v80();
    virtual void v81();
    virtual void v82();
    virtual void v83();
    virtual void v84();
    virtual void v85();
    virtual void v86();
    virtual void v87();
    virtual void v88();
    virtual void v89();
    virtual void v90();
    virtual void v91();
    virtual void v92();
    virtual void v93();
    virtual void v94();
    virtual void v95();
    virtual void v96();
    virtual void v97();
    virtual void v98();
    virtual void v99();
    virtual void v100();
    virtual void v101();
    virtual void v102();
    virtual void v103();
    virtual void v104();
    virtual void v105(void* p);
};
#endif
struct C_@A3@ {
    s32 unk0;
    u32 unk4;
    u32 unk8;
    C_@A3@() : unk0(0) {}
    virtual void v0();
    ~C_@A3@() {}
};
struct C_@A2@ : C_@A3@ {
    u8 unk10;
    C_@A2@(u8 v) : unk10(v) {}
    virtual void v0();
};
extern "C" void* D_@A1@;
extern "C" R_W18* func_@A0@(void* g, s32 a, s32 b);
extern "C" void func_@SELF@(void* s, u8 v) {
    R_W18* r = func_@A0@(D_@A1@, 0, 0);
    if (r) {
        C_@A2@ t(v);
        r->v105(&t);
    }
}
