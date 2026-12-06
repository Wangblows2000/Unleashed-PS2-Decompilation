#include "common.h"
struct Q { u32 d[4]; };
extern "C" int func_001F5230(void*, void*);
extern "C" void func_001F5B10(Q*);
extern "C" void SqObject_RawSetStringObject(void*, void*, Q*);
extern "C" void SquirrelObject_Destruct(Q*, int);
extern "C" void SquirrelObject_Construct(Q*);
extern "C" void func_001F5B80(Q*, int);
extern "C" void SquirrelObject_OperatorAssign(Q*, Q*);
extern "C" void func_001F5340(Q*, void*, void*);
extern "C" void func_001F4870(Q*, void*);
extern "C" u8 D_007A64C0[];
extern "C" u8 D_007A64B8[];
extern "C" u8 D_007A64B0[];
extern "C" u8 D_007A64A8[];
extern "C" u8 D_007A64A0[];
extern "C" void SqClass_InitObjectTableAndHierarchy(void* self) {
    Q q50; Q q40; Q q30; Q q20;
    if (!func_001F5230(self, D_007A64C0)) {
        func_001F5B10(&q50);
        SqObject_RawSetStringObject(self, D_007A64B8, &q50);
        SquirrelObject_Destruct(&q50, -1);
    }
    SquirrelObject_Construct(&q40);
    if (!func_001F5230(self, D_007A64B0)) {
        func_001F5B80(&q30, 0);
        SquirrelObject_OperatorAssign(&q40, &q30);
        SquirrelObject_Destruct(&q30, -1);
        SqObject_RawSetStringObject(self, D_007A64A8, &q40);
    } else {
        func_001F5340(&q20, self, D_007A64A0);
        SquirrelObject_OperatorAssign(&q40, &q20);
        SquirrelObject_Destruct(&q20, -1);
    }
    func_001F4870(&q40, self);
    SquirrelObject_Destruct(&q40, -1);
}
/* SqClass_InitObjectTableAndHierarchy was func_000D42E0 (address 0x000D42E0); evidence: analysis/naming/names.csv */
