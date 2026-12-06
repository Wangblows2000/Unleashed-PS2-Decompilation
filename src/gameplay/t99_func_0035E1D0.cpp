#include "common.h"
struct Obj { char pad[0x10]; };
extern Obj D_0087C7C0[];
extern void* D_00872D88;
extern s8 D_00872D50;
extern char D_00886B30[];
extern char D_007E9EF0[];
struct CB {
    long use;
    long weak;
    virtual ~CB();
    virtual void dispose();
    virtual void destroy();
    void add_ref() { use++; }
    void release() {
        if (--use == 0) {
            dispose();
            if (--weak == 0) destroy();
        }
    }
};
struct SC {
    CB* pi;
    SC(const SC& r) : pi(r.pi) { if (pi != 0) pi->add_ref(); }
    ~SC() { if (pi != 0) pi->release(); }
};
struct SP {
    void* px;
    SC pn;
};
struct S35 { char pad[0x20]; s32 w20; char pad24[0xC]; char m30[0x10]; s32 w40; };
extern "C" void CMessageManager_Construct(void* o);
extern "C" void CMessageManager_Destruct();
extern "C" void func_00539F80(void* o, void* f, void* d);
extern "C" s32 func_0010A090(void*, s32);
extern "C" SP Message_MsgGetPosition_MakeSharedPtr(void*);
extern "C" s32 func_0010BB70(s32);
extern "C" void InvokeTargetByIdWithFileLine(void*, char*, s32, s32, SP);
extern "C" char* func_0035E1D0(S35* s, void* a) {
    if (s->w20) {
        if (!D_00872D88) {
            if (!D_00872D50) {
                CMessageManager_Construct(D_0087C7C0);
                func_00539F80(D_0087C7C0, (void*)CMessageManager_Destruct, D_00886B30);
                D_00872D50 = 1;
            }
            D_00872D88 = D_0087C7C0;
        }
        s32 r = func_0010A090(D_00872D88, s->w40);
        if (r == s->w20) {
            InvokeTargetByIdWithFileLine(a, D_007E9EF0, 0xD1, func_0010BB70(s->w20), SP(Message_MsgGetPosition_MakeSharedPtr(s->m30)));
        } else {
            s->w20 = 0;
        }
    }
    return s->m30;
}
