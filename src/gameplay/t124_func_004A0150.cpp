#include "common.h"
class UnkVirt_004A0150 {
public:
    char pad[0x1C];
    virtual void v0();virtual void v1();virtual void v2();virtual void v3();virtual void v4();virtual void v5();virtual void v6();virtual void v7();virtual void v8();virtual void v9();virtual void v10();virtual void v11();virtual void v12();virtual void v13();virtual void v14();virtual void v15();virtual void v16();virtual void v17();virtual void v18();virtual void v19();virtual void v20();virtual void v21();virtual void v22();virtual void v23();virtual void v24();virtual void v25();virtual void v26();virtual void v27();virtual void v28();virtual void v29();virtual void v30();virtual void v31();virtual void v32();virtual void v33();virtual void v34();virtual void v35();virtual void v36();virtual void v37();virtual void v38();virtual void v39();virtual void v40();virtual void v41();virtual void v42();virtual void v43();virtual void v44();virtual void v45();virtual void v46();virtual void v47();virtual void v48();virtual void v49();virtual void v50();virtual void v51();virtual void v52();virtual void v53();virtual void v54();virtual void v55();virtual void v56();virtual void v57();virtual void v58();virtual void v59();virtual void v60();virtual void v61();virtual void v62();virtual void v63();virtual void v64();virtual void v65();virtual void v66();virtual void v67();virtual void v68();virtual void v69();virtual void v70();virtual void v71();virtual void v72();virtual void v73();virtual void v74();virtual void v75();virtual void v76();virtual void v77();virtual void v78();virtual void v79();virtual void v80();virtual void v81();virtual void v82();virtual void v83();virtual void v84();virtual void v85();virtual void v86();virtual void v87();virtual void v88();virtual void v89();virtual void v90();virtual void v91();virtual void v92();virtual void v93();virtual void v94();virtual void v95();virtual void v96();virtual void v97();virtual void v98();virtual void v99();virtual void v100();virtual void v101();virtual void v102();virtual void v103();virtual void v104();virtual void v105();virtual void v106();virtual void v107();virtual void v108();virtual void v109();virtual void v110();virtual void v111();virtual void v112();virtual void v113();virtual void v114();virtual void v115();virtual void v116();virtual void v117();virtual void v118();virtual void v119();virtual void v120();virtual void v121();virtual void v122();virtual void v123();virtual void v124();virtual void v125();virtual void v126();virtual void v127();virtual void v128();virtual void v129();virtual void v130();virtual void v131();virtual void v132();virtual void v133();virtual void v134();virtual void v135();virtual void v136();virtual void v137();virtual void v138();virtual void v139();virtual void v140();virtual void v141();virtual void v142();virtual void v143();virtual void v144();virtual void v145();virtual void v146();virtual void v147();virtual void v148();virtual void v149();virtual void v150();virtual void v151();virtual void v152();virtual void v153();virtual void v154();virtual void v155();virtual void v156();virtual void v157();virtual void v158();virtual void v159();virtual void v160();virtual void v161();virtual void v162();virtual void v163();virtual void v164();virtual void v165();virtual void v166();virtual void v167();virtual void v168();virtual void v169();virtual void v170();virtual void v171();virtual void v172();virtual void v173();virtual void v174();virtual void v175();virtual void v176();virtual void v177();virtual void v178();virtual void v179();
    virtual void v180(s32 on);
};
struct M { char b[0x40]; } __attribute__((aligned(16)));
struct O {
    char pad0[0xD0]; UnkVirt_004A0150* fD0;
    char padD4[0x3FC - 0xD4]; char m3FC[0x12C0 - 0x3FC];
    u8 b12C0; char p12C1[0x12CC - 0x12C1]; s32 f12CC;
    char p12D0[0x1400 - 0x12D0]; s32 f1400; s32 f1404; s32 f1408;
};
extern "C" {
void func_004A03F0(O*);
void func_004A0400(O*, u8);
void func_002D62C0(void*, s32);
void func_002D6320(void*, s32);
void func_0016DDB0(O*, M*);
void func_001FA0D0(M*, f32, f32, f32);
void func_002AF3C0(void*);
void func_002AF400();
void func_00539F80(void*, void (*)(), void*);
s32 func_002AF780(void*, int, void*, void*, int);
void func_002AFC50(void*, s32);
extern char D_0087C600[];
extern char D_00898280[];
extern void* D_00873234;
extern s8 D_00872CEC;
}
inline void* getS() {
    if (!D_00873234) {
        if (!D_00872CEC) {
            func_002AF3C0(D_0087C600);
            func_00539F80(D_0087C600, func_002AF400, D_00898280);
            D_00872CEC = 1;
        }
        D_00873234 = D_0087C600;
    }
    return D_00873234;
}
extern "C" void func_004A0150(O* self, u8 on) {
    self->b12C0 = on;
    func_004A03F0(self);
    func_004A0400(self, on);
    self->f12CC = 0;
    if (on) {
        UnkVirt_004A0150* o = self->fD0;
        func_002D62C0(self->m3FC, 0x12);
        o->v180(1);
        if (self->f1400 == -1) {
            M m;
            func_0016DDB0(self, &m);
            func_001FA0D0(&m, 0.0f, 0.6f, 0.0f);
            UnkVirt_004A0150* o2 = self->fD0;
            self->f1400 = func_002AF780(getS(), 0x154, &m, o2, 0);
        }
    } else {
        UnkVirt_004A0150* o = self->fD0;
        func_002D6320(self->m3FC, 0x12);
        o->v180(0);
        if (self->f1400 != -1) { func_002AFC50(getS(), self->f1400); self->f1400 = -1; }
        if (self->f1404 != -1) { func_002AFC50(getS(), self->f1404); self->f1404 = -1; }
        if (self->f1408 != -1) { func_002AFC50(getS(), self->f1408); self->f1408 = -1; }
    }
}
