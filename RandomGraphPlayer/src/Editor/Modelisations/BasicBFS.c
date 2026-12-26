#include "Editor/Modelisations/BasicBFS.h"
#include "Editor/GraphData.h"

struct RGP_GraphBfsData_s
{
    RGP_GraphArcID_t* stack;
    int32_t weight;
};

void RGP_GraphPlayerStartBfs(RGP_EditorScene_t* scene, RGP_GraphPlayerInfo_t* info)
{
    RGP_GraphPlayerData_t* data = RGP_GraphPlayerBfsCreateData(scene, info);

    RGP_GraphPlayerSetupWorker(
            data,
            (RGP_RoutineFunc_t)RGP_GraphPlayerBfsInit,
            (RGP_RoutineFunc_t)RGP_GraphPlayerBfsUpdate,
            (RGP_RoutineFunc_t)RGP_GraphPlayerBfsShutdown
        );
}

static void RGP_GraphPlayerProcessWeight(RGP_GraphPlayerData_t* data)
{
    RGP_GraphBfsData_t* bfsData = data->userData;

    RGP_StringFormat(data->additionalInfo, RGP_GRAPH_PLAYER_INFO_LEN, "weight:%d", bfsData->weight);
}

void RGP_GraphPlayerStopBfs(RGP_GraphPlayerData_t* data)
{
    RGP_GraphPlayerMarkAsFinished(data);
    RGP_LOG_TRACE("BFS stopped");
}

RGP_GraphPlayerData_t* RGP_GraphPlayerBfsCreateData(RGP_EditorScene_t* scene, RGP_GraphPlayerInfo_t* info)
{
    RGP_GraphBfsData_t* data = malloc(sizeof(*data));
    RGP_ASSERT(data != NULL, "failed to allocate data for traversal");

    RGP_GraphPlayerData_t* traversal = RGP_GraphPlayerCreate(scene);
    data->stack = RGP_ListInit(scene->pointCount, *data->stack);
    data->weight = 0;

    RGP_GraphPlayerInit(traversal, info, data);

    return traversal;
}

void RGP_GraphPlayerBfsDestroyData(RGP_GraphPlayerData_t* data)
{
    RGP_ASSERT(data != NULL, "data should not be NULL");

    RGP_GraphBfsData_t* bfsData = data->userData;
    RGP_ListDelete(bfsData->stack);

    RGP_GraphPlayerShutdown(data);

    free(bfsData);

    RGP_GraphPlayerDestroy(data);
}

void RGP_GraphPlayerBfsInit(RGP_GraphPlayerData_t* data)
{
    RGP_GraphPoint_t* startPoint = &data->ctx->graphPoints[0];
    RGP_ASSERT(startPoint != NULL, "failed to retreive the first point");

    RGP_GraphBfsData_t* bfsData = data->userData;
    for(int32_t i = 0; i < startPoint->nextCount; ++i)
    {
        RGP_ListAddCpy(bfsData->stack, &startPoint->nexts[i]);
    }
    RGP_GraphPlayerCurrentIt(data, startPoint->id);

    RGP_LOG_TRACE("BFS started");
}

static void RGP_GraphPlayerBfsIterate(RGP_GraphPlayerData_t* data)
{
    RGP_GRAPH_PLAYER_DELAYED_ITERATION_START
    {
        RGP_GraphPlayerProcessWeight(data);
        RGP_GraphBfsData_t* bfsData = data->userData;
        int32_t listCount = RGP_ListGetCount(bfsData->stack);
        if(listCount == 0)
        {
            RGP_GraphPlayerStopBfs(data);
            return;
        }

        RGP_GraphPointMark_t* marks = RGP_GraphPlayerGetMarks(data);

        RGP_GraphPointID_t currentIt = RGP_GraphPlayerCurrentIt(data, RGP_GRAPH_INVALID_ID);
        RGP_GraphPointMarkPoint(marks, currentIt);

        RGP_GraphArcID_t itEnd = bfsData->stack[0];
        RGP_ListRemoveAt(bfsData->stack, 0, 0);
        RGP_GraphArc_t* arc = RGP_GraphGetArcByID(data->ctx, itEnd);

        currentIt = RGP_GraphPlayerCurrentIt(data, arc->end);

        if(RGP_GraphPointIsMarked(marks, currentIt))
        {
            return;
        }

        bfsData->weight += arc->valueA;
        RGP_GraphPlayerOverstateArc(data, arc->id);

        RGP_GraphPoint_t* point = RGP_GraphGetPointByID(data->ctx, currentIt);
        for(int32_t i = 0; i < point->nextCount; ++i)
        {
            RGP_GraphArc_t* arc = RGP_GraphGetArcByID(data->ctx, point->nexts[i]);
            if(!RGP_GraphPointIsMarked(marks, arc->end))
            {
                RGP_ListAddCpy(bfsData->stack, &arc->id);
            }
        }
    }
    RGP_GRAPH_PLAYER_DELAYED_ITERATION_END
}

void RGP_GraphPlayerBfsUpdate(RGP_GraphPlayerData_t* data)
{
    RGP_GraphPlayerSecureUpdate(data, RGP_GraphPlayerBfsIterate);
}

void RGP_GraphPlayerBfsShutdown(RGP_GraphPlayerData_t* data)
{
    if(data->defaults.onEndCallback)
    {
        data->defaults.onEndCallback(data);
    }

    RGP_GraphPlayerBfsDestroyData(data);
}
