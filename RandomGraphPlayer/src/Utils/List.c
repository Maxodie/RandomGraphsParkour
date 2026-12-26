#include "Utils/List.h"
#include <ILDA_utils/ILDA_utils.h>

void* RGP_ListInit_imp(int32_t reserve, size_t typeSize)
{
    RGP_ASSERT(reserve != 0 && typeSize != 0, "default reserve size and type size should not be 0");
    void* data = malloc(sizeof(RGP_ListData_t) + reserve * typeSize);
    if(!data)
    {
        RGP_LOG_ERROR("allocation returned NULL");
        return data;
    }

    RGP_ListData_t* listData = data;
    listData->size = reserve;
    listData->dataSize = typeSize;
    listData->count = 0;

    return data + sizeof(RGP_ListData_t);
}

void RGP_ListDelete_imp(void** list)
{
    RGP_ASSERT(list != NULL, "list should not be NULL");
    free(*list - sizeof(RGP_ListData_t));
    *list = NULL;
}

int32_t RGP_ListAddUb_imp(void** list)
{
    RGP_ASSERT(list != NULL && *list, "given list should not be NULL");
    RGP_ListData_t* listData = *list - sizeof(RGP_ListData_t);

    if(listData->count >= listData->size)
    {
        void* newData = realloc(listData, sizeof(RGP_ListData_t) + listData->size * 2 * listData->dataSize); //reallocate x2 the size of the list
        if(!newData)
        {
            RGP_LOG_ERROR("failed to realloc data");
            return 0;
        }
        listData = newData;

        listData->size *= 2;
        *list = (void*)((uintptr_t)listData + sizeof(RGP_ListData_t));
    }

    ++listData->count;
    return listData->count - 1;
}

int32_t RGP_ListAddCpy_imp(void** list, const void* value)
{
    int32_t i = RGP_ListAddUb_imp(list);

    RGP_ListData_t* listData = *list - sizeof(RGP_ListData_t);
    memcpy(*list + (uintptr_t)(listData->count - 1) * listData->dataSize, value, listData->dataSize);
    return i;
}

int32_t RGP_ListContains_imp(void* list, void* value)
{
    RGP_ASSERT(list != NULL, "given list should not be NULL");
    RGP_ListData_t* listData = list - sizeof(RGP_ListData_t);
    for(int32_t i = 0; i < listData->count; ++i)
    {
        if(memcmp(list + (uintptr_t)i * (uintptr_t)listData->dataSize, value, listData->dataSize) == 0)
        {
            return i;
        }
    }
    return -1;
}

void RGP_ListClear_imp(void* list)
{
    RGP_ASSERT(list != NULL, "given list should not be NULL");

    RGP_ListData_t* listData = list - sizeof(RGP_ListData_t);
    listData->count = 0;
}

void RGP_ListRemoveLast_imp(void* list)
{
    RGP_ASSERT(list != NULL, "given list should not be NULL");

    RGP_ListData_t* listData = list - sizeof(RGP_ListData_t);
    if(listData->count > 0)
    {
        --listData->count;
    }
}

void RGP_ListRemoveAt_imp(void* list, int32_t id, Bool shouldSwap)
{
    RGP_ASSERT(list != NULL, "given list should not be NULL");

    RGP_ListData_t* listData = list - sizeof(RGP_ListData_t);
    if(listData->count == 0)
    {
        return;
    }
    RGP_ASSERT(id < listData->count, "the given id must be in range of 0 and %zu", listData->count);

    --listData->count;
    if(shouldSwap)
    {
        memcpy(list + (uintptr_t)id * listData->dataSize, list + (uintptr_t)listData->count * listData->dataSize, listData->dataSize);
    }
    else
    {
        memcpy(list + (uintptr_t)id * listData->dataSize, list + (uintptr_t)(id + 1) * listData->dataSize, listData->dataSize * (uintptr_t)(listData->count - id));
    }
}
