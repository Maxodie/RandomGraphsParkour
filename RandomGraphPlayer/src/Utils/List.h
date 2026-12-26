#pragma once
#include "Core.h"

struct RGP_ListData_s
{
    size_t dataSize;
    int32_t size;
    int32_t count;
};

#define RGP_ListInit(reserve, type) RGP_ListInit_imp(reserve, sizeof(type))
#define RGP_ListDelete(list) RGP_ListDelete_imp((void**)&list)

#define RGP_ListAddCpy(list, value) RGP_ListAddCpy_imp((void**)&list, value)
#define RGP_ListAddCpyR(list, value) { void* r = value; RGP_ListAddCpy_imp((void**)&list, &r); }
#define RGP_ListAddUb(list) RGP_ListAddUb_imp((void**)&list)

//return -1 if not found, otherwise return the index
#define RGP_ListContains(list, value) RGP_ListContains_imp((void*)list, value)

#define RGP_ListRemoveLast(list) RGP_ListRemoveLast_imp((void*)list)
#define RGP_ListRemoveAt(list, id, shouldSwap) RGP_ListRemoveAt_imp((void*)list, id, shouldSwap)
#define RGP_ListClear(list) RGP_ListClear_imp((void*)list)

#define RGP_ListGetCount(list) ((RGP_ListData_t*)((uintptr_t)list - sizeof(RGP_ListData_t)))->count

void* RGP_ListInit_imp(int32_t reserve, size_t typeSize);
void RGP_ListDelete_imp(void** list);

int32_t RGP_ListAddUb_imp(void** list);
int32_t RGP_ListAddCpy_imp(void** list, const void* value);

int32_t RGP_ListContains_imp(void* list, void* value);

//must not shrink array
void RGP_ListClear_imp(void* list);
void RGP_ListRemoveLast_imp(void* list);
void RGP_ListRemoveAt_imp(void* list, int32_t id, Bool shouldSwap);
