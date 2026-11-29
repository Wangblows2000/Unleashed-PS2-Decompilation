#include "common.h"
struct Str { char pad[0x1C]; char _val[1]; };
union Val { Str* pString; void* p; struct Closure* pClosure; struct Proto* pProto; };
struct Obj { u32 _type; Val _unVal; };
struct OuterVar { u32 _type; Obj _name; Obj _src; };
struct Instr { u32 a, b; };
struct Proto {
    char pad[0x4C];
    s32 _noutervalues;
    OuterVar* _outervalues;
    char pad2[0x58 - 0x54];
    Instr _instructions[1];
};
struct Closure { char pad[0x20]; Obj _function; Obj* _outervalues; };
struct CI { Instr* _ip; char pad[4]; Obj _closure; char pad2[0x1C - 0x10]; s32 _prevstkbase; char pad3[0x34 - 0x20]; };
struct VM { char pad[0x34]; s32 _stackbase; char pad2[0x60 - 0x38]; CI* _callsstack; u32 _callsstacksize; };
extern "C" void func_001576B0(VM* v, Obj* o);
extern "C" const char* func_0013FB60(Proto* f, VM* v, u32 stackbase, u32 idx, u32 nseq);
extern "C" const char* func_0011A990(VM* v, u32 level, u32 idx) {
    u32 cstksize = v->_callsstacksize;
    u32 lvl = (cstksize - level) - 1;
    s32 stackbase = v->_stackbase;
    if (lvl < cstksize) {
        for (u32 i = 0; i < level; i++) {
            CI& ci = v->_callsstack[(cstksize - i) - 1];
            stackbase -= ci._prevstkbase;
        }
        CI& ci = v->_callsstack[lvl];
        if (ci._closure._type != 0x08000100)
            return 0;
        Closure* c = ci._closure._unVal.pClosure;
        Proto* func = c->_function._unVal.pProto;
        if (func->_noutervalues > (s32)idx) {
            func_001576B0(v, &c->_outervalues[idx]);
            return &func->_outervalues[idx]._name._unVal.pString->_val[0];
        }
        idx -= func->_noutervalues;
        return func_0013FB60(func, v, stackbase, idx, (s32)(ci._ip - func->_instructions) - 1);
    }
    return 0;
}
