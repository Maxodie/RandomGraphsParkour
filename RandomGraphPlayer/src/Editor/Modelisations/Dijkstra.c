#include "Editor/Modelisations/Dijkstra.h"
#include "Editor/GraphData.h"
#include "Editor/GraphPlayer.h"

struct RGP_GraphDijkstraData_s
{
    int32_t* shortestDist;//id order based on the order of the graph at initialisation time
    RGP_GraphPointID_t* shortestPred;//id order based on the order of the graph at initialisation time
    RGP_GraphPointID_t* pivot;
    int32_t arcIt;
};

void RGP_GraphPlayerStartDijkstra(RGP_EditorScene_t* scene, RGP_GraphPlayerInfo_t* info)
{
    RGP_GraphPlayerData_t* data = RGP_GraphPlayerDijkstraCreateData(scene, info);

    RGP_GraphPlayerSetupWorker(
            data,
            (RGP_RoutineFunc_t)RGP_GraphPlayerDijkstraInit,
            (RGP_RoutineFunc_t)RGP_GraphPlayerDijkstraUpdate,
            (RGP_RoutineFunc_t)RGP_GraphPlayerDijkstraShutdown
        );
}

static void RGP_GraphPlayerProcessWeight(RGP_GraphPlayerData_t* data)
{
    RGP_GraphDijkstraData_t* dijkstraData = data->userData;
    int32_t count = RGP_ListGetCount(dijkstraData->shortestPred);
    int32_t totalWeight = 0;
    for(int32_t i = 0; i < count; ++i)
    {
        if(dijkstraData->shortestPred[i] != RGP_GRAPH_INVALID_ID)
        {
            RGP_GraphArc_t* arc = RGP_GraphGetArcFromAToB(data->ctx, dijkstraData->shortestPred[i], data->ctx->graphPoints[i].id);
            totalWeight += arc->valueA;
        }
    }
    RGP_StringFormat(data->additionalInfo, RGP_GRAPH_PLAYER_INFO_LEN, "weight:%d", totalWeight);
}

void RGP_GraphPlayerStopDijkstra(RGP_GraphPlayerData_t* data)
{
    RGP_GraphPlayerMarkAsFinished(data);
    RGP_LOG_TRACE("Dijkstra stopped");
}

RGP_GraphPlayerData_t* RGP_GraphPlayerDijkstraCreateData(RGP_EditorScene_t* scene, RGP_GraphPlayerInfo_t* info)
{
    RGP_GraphDijkstraData_t* data = malloc(sizeof(*data));
    RGP_ASSERT(data != NULL, "failed to allocate data for parkour");

    RGP_GraphPlayerData_t* traversalData = RGP_GraphPlayerCreate(scene);
    data->shortestDist = RGP_ListInit(scene->pointCount, *data->shortestDist);
    data->shortestPred = RGP_ListInit(scene->pointCount, *data->shortestPred);
    data->pivot = RGP_ListInit(scene->pointCount, *data->pivot);

    RGP_GraphPlayerInit(traversalData, info, data);

    return traversalData;
}

void RGP_GraphPlayerDijkstraDestroyData(RGP_GraphPlayerData_t* data)
{
    RGP_ASSERT(data != NULL, "data should not be NULL");

    RGP_GraphDijkstraData_t* dijkstraData = data->userData;
    RGP_ListDelete(dijkstraData->pivot);
    RGP_ListDelete(dijkstraData->shortestPred);
    RGP_ListDelete(dijkstraData->shortestDist);

    RGP_GraphPlayerShutdown(data);

    free(dijkstraData);

    RGP_GraphPlayerDestroy(data);
}

void RGP_GraphPlayerDijkstraInit(RGP_GraphPlayerData_t* data)
{
    RGP_GraphPoint_t* startPoint = &data->ctx->graphPoints[0];
    RGP_ASSERT(startPoint != NULL, "failed to retreive the first point");

    RGP_GraphDijkstraData_t* dijkstraData = data->userData;

    static const int32_t maxDist = INT32_MAX;
    static const int32_t invalidID = RGP_GRAPH_INVALID_ID;
    for(int32_t i = 0; i < data->ctx->pointCount; ++i)
    {
        RGP_ListAddCpy(dijkstraData->shortestDist, &maxDist);
        RGP_ListAddCpy(dijkstraData->shortestPred, &invalidID);
    }

    dijkstraData->shortestDist[0] = 0;
    dijkstraData->arcIt = 0;

    RGP_LOG_TRACE("Dijkstra started");
}

static void RGP_GraphPlayerDijkstraIterate(RGP_GraphPlayerData_t* data)
{
    RGP_GRAPH_PLAYER_DELAYED_ITERATION_START
    {
        RGP_GraphDijkstraData_t* dijkstraData = data->userData;

        //take a pivot with shortest dist
        RGP_GraphPointID_t pivotID = RGP_GraphPlayerCurrentIt(data, RGP_GRAPH_INVALID_ID);
        int32_t pivotNextCount = 0;
        RGP_GraphPoint_t* pivot = NULL;
        int32_t pivotIt = -1;
        if(pivotID != RGP_GRAPH_INVALID_ID)
        {
            pivot = RGP_GraphGetPointByID(data->ctx, pivotID);
            pivotIt = RGP_GraphGetPointItByID(data->ctx, pivotID);
            pivotNextCount = pivot->nextCount;
        }

        RGP_GraphPlayerProcessWeight(data);

        if(pivotID == RGP_GRAPH_INVALID_ID || dijkstraData->arcIt >= pivotNextCount)
        {
            int32_t minDist = INT32_MAX;
            pivotID = RGP_GRAPH_INVALID_ID;

            for(int32_t j = 0; j < data->ctx->pointCount; ++j)
            {
                if(RGP_ListContains(dijkstraData->pivot, &data->ctx->graphPoints[j].id) == -1)
                {
                    if(dijkstraData->shortestDist[j] < minDist)
                    {
                        pivotIt = j;
                        pivotID = data->ctx->graphPoints[j].id;
                        minDist = dijkstraData->shortestDist[pivotIt];
                    }
                }
            }

            if(pivotID == RGP_GRAPH_INVALID_ID)
            {
                RGP_GraphPlayerStopDijkstra(data);
                return;
            }

            dijkstraData->arcIt = 0;
            pivot = &data->ctx->graphPoints[pivotIt];
            RGP_GraphPlayerCurrentIt(data, pivot->id);
            RGP_ListAddCpy(dijkstraData->pivot, &pivot->id);

            if(pivot->nextCount > 0)
            {
                RGP_GraphPlayerOverstateArc(data, pivot->nexts[0]);
            }

            return;
        }

        RGP_GraphArc_t* arc = RGP_GraphGetArcByID(data->ctx, pivot->nexts[dijkstraData->arcIt]);

        RGP_GraphPoint_t* end = RGP_GraphGetPointByID(data->ctx, arc->end);
        if(RGP_ListContains(dijkstraData->pivot, &end->id) == -1)
        {
            int32_t endIt = RGP_GraphGetPointItByID(data->ctx, end->id);
            int32_t dist = dijkstraData->shortestDist[pivotIt] + arc->valueA;
            if(dist < dijkstraData->shortestDist[endIt])
            {
                if(dijkstraData->shortestPred[endIt] != RGP_GRAPH_INVALID_ID)
                {
                    RGP_GraphArc_t* lastPred = RGP_GraphGetArcFromAToB(data->ctx, dijkstraData->shortestPred[endIt], arc->end);
                    RGP_GraphPlayerUnderstateArc(data, lastPred->id);
                }

                RGP_GraphPlayerOverstateArc(data, arc->id);
                dijkstraData->shortestDist[endIt] = dist;
                dijkstraData->shortestPred[endIt] = pivot->id;
            }
            else
            {
                RGP_GraphPlayerUnderstateArc(data, arc->id);
            }
        }
        else
        {
            RGP_GraphPlayerUnderstateArc(data, arc->id);
        }

        ++dijkstraData->arcIt;
        if(dijkstraData->arcIt > pivotNextCount)
        {
            RGP_GraphPlayerOverstateArc(data, pivot->nexts[dijkstraData->arcIt]);
        }
    }
    RGP_GRAPH_PLAYER_DELAYED_ITERATION_END
}

void RGP_GraphPlayerDijkstraUpdate(RGP_GraphPlayerData_t* data)
{
    RGP_GraphPlayerSecureUpdate(data, RGP_GraphPlayerDijkstraIterate);
}

void RGP_GraphPlayerDijkstraShutdown(RGP_GraphPlayerData_t* data)
{
    if(data->defaults.onEndCallback)
    {
        data->defaults.onEndCallback(data);
    }

    RGP_GraphPlayerDijkstraDestroyData(data);
}
