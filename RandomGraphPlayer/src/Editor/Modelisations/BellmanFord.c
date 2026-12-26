#include "Editor/Modelisations/BellmanFord.h"
#include "Editor/GraphData.h"

struct RGP_GraphBellmanFordData_s
{
    int32_t* shortestDist;//id order based on the order of the graph at initialisation time
    RGP_GraphPointID_t* shortestPred;//id order based on the order of the graph at initialisation time
    int32_t pointIt;
    int32_t arcIt;
};

void RGP_GraphPlayerStartBellmanFord(RGP_EditorScene_t* scene, RGP_GraphPlayerInfo_t* info)
{
    RGP_GraphPlayerData_t* data = RGP_GraphPlayerBellmanFordCreateData(scene, info);

    RGP_GraphPlayerSetupWorker(
            data,
            (RGP_RoutineFunc_t)RGP_GraphPlayerBellmanFordInit,
            (RGP_RoutineFunc_t)RGP_GraphPlayerBellmanFordUpdate,
            (RGP_RoutineFunc_t)RGP_GraphPlayerBellmanFordShutdown
        );
}

static void RGP_GraphPlayerProcessWeight(RGP_GraphPlayerData_t* data)
{
    RGP_GraphBellmanFordData_t* bellmanData = data->userData;
    int32_t count = RGP_ListGetCount(bellmanData->shortestPred);
    int32_t totalWeight = 0;
    for(int32_t i = 0; i < count; ++i)
    {
        if(bellmanData->shortestPred[i] != RGP_GRAPH_INVALID_ID)
        {
            RGP_GraphArc_t* arc = RGP_GraphGetArcFromAToB(data->ctx, bellmanData->shortestPred[i], data->ctx->graphPoints[i].id);
            totalWeight += arc->valueA;
        }
    }
    RGP_StringFormat(data->additionalInfo, RGP_GRAPH_PLAYER_INFO_LEN, "weight:%d", totalWeight);
}

void RGP_GraphPlayerStopBellmanFord(RGP_GraphPlayerData_t* data)
{
    // RGP_GraphPointID_t* path = RGP_ListInit(data->ctx->pointCount, *path);
    // RGP_GraphFindShortestPath(data->ctx, bellmanData->shortestPred, path, data->ctx->graphPoints[4].id);
    //
    // int32_t count = RGP_ListGetCount(path);
    // RGP_StringFormat(data->additionalInfo, RGP_GRAPH_PLAYER_INFO_LEN, "%s", RGP_GraphGetPointByID(data->ctx, data->ctx->graphPoints[4].id)->value);
    // for(int32_t i = count - 1; i >= 0; --i)
    // {
    //     RGP_LOG_TRACE("%s", data->additionalInfo);
    //     char nextPath[RGP_GRAPH_PLAYER_INFO_LEN];
    //     RGP_StringFormat(nextPath, RGP_GRAPH_PLAYER_INFO_LEN, "%s->%s", data->additionalInfo, RGP_GraphGetPointByID(data->ctx, path[i])->value);
    //     strcpy(data->additionalInfo, nextPath);
    // }

    RGP_GraphPlayerMarkAsFinished(data);

    RGP_LOG_TRACE("Bellman-Ford stopped");
}

RGP_GraphPlayerData_t* RGP_GraphPlayerBellmanFordCreateData(RGP_EditorScene_t* scene, RGP_GraphPlayerInfo_t* info)
{
    RGP_GraphBellmanFordData_t* data = malloc(sizeof(*data));
    RGP_ASSERT(data != NULL, "failed to allocate data for traversal");

    RGP_GraphPlayerData_t* traversal = RGP_GraphPlayerCreate(scene);
    data->shortestDist = RGP_ListInit(scene->pointCount, *data->shortestDist);
    data->shortestPred = RGP_ListInit(scene->pointCount, *data->shortestPred);
    data->pointIt = 0;
    data->arcIt = 0;

    RGP_GraphPlayerInit(traversal, info, data);

    return traversal;
}

void RGP_GraphPlayerBellmanFordDestroyData(RGP_GraphPlayerData_t* data)
{
    RGP_ASSERT(data != NULL, "data should not be NULL");

    RGP_GraphBellmanFordData_t* bellmanData = data->userData;
    RGP_ListDelete(bellmanData->shortestPred);
    RGP_ListDelete(bellmanData->shortestDist);

    RGP_GraphPlayerShutdown(data);

    free(bellmanData);

    RGP_GraphPlayerDestroy(data);
}

void RGP_GraphPlayerBellmanFordInit(RGP_GraphPlayerData_t* data)
{
    RGP_GraphPoint_t* startPoint = &data->ctx->graphPoints[0];
    RGP_ASSERT(startPoint != NULL, "failed to retreive the first point");

    RGP_GraphBellmanFordData_t* bellmanData = data->userData;

    static const int32_t maxDist = INT32_MAX;
    static const int32_t invalidID = RGP_GRAPH_INVALID_ID;
    for(int32_t i = 0; i < data->ctx->pointCount; ++i)
    {
        RGP_ListAddCpy(bellmanData->shortestDist, &maxDist);
        RGP_ListAddCpy(bellmanData->shortestPred, &invalidID);
    }

    bellmanData->shortestDist[0] = 0;
    bellmanData->pointIt = 1;
    RGP_GraphPlayerCurrentIt(data, startPoint->id);

    RGP_LOG_TRACE("Bellman-Ford started");
}

static void RGP_GraphPlayerBellmanFordIterate(RGP_GraphPlayerData_t* data)
{
    RGP_GRAPH_PLAYER_DELAYED_ITERATION_START
    {
        RGP_GraphBellmanFordData_t* bellmanData = data->userData;

        RGP_GraphPointID_t currentIt = RGP_GraphPlayerCurrentIt(data, -1);

        int32_t j = bellmanData->arcIt;

        RGP_GraphArc_t* arc = &data->ctx->arcs[j];
        int32_t startIt = RGP_GraphGetPointItByID(data->ctx, arc->start);
        int32_t endIt = RGP_GraphGetPointItByID(data->ctx, arc->end);
        RGP_ASSERT(startIt >= 0, "start id of the arc is invalid");
        RGP_ASSERT(endIt >= 0, "end id of the arc is invalid");

        if(bellmanData->shortestDist[startIt] != INT32_MAX)
        {
            int32_t dist = bellmanData->shortestDist[startIt] + arc->valueA;

            if(dist < bellmanData->shortestDist[endIt])
            {
                if(bellmanData->shortestPred[endIt] != RGP_GRAPH_INVALID_ID)
                {
                    RGP_GraphPlayerUnderstateArcByPoints(data, bellmanData->shortestPred[endIt], arc->end);
                }

                RGP_GraphPlayerOverstateArc(data, arc->id);
                bellmanData->shortestDist[endIt] = dist;
                bellmanData->shortestPred[endIt] = arc->start;
            }
            else if(bellmanData->shortestPred[endIt] != arc->start)
            {
                RGP_GraphPlayerUnderstateArc(data, arc->id);
            }
        }
        else
        {
            RGP_GraphPlayerUnderstateArc(data, arc->id);
        }

        ++bellmanData->arcIt;
        if(bellmanData->arcIt == data->ctx->arcCount)
        {
            bellmanData->arcIt = 0;
            RGP_GraphPlayerCurrentIt(data, data->ctx->graphPoints[bellmanData->pointIt].id);
            ++bellmanData->pointIt;
        }

        RGP_GraphPlayerProcessWeight(data);

        if(bellmanData->arcIt * bellmanData->pointIt >= data->ctx->pointCount * (data->ctx->arcCount - 1))
        {
            RGP_GraphPlayerStopBellmanFord(data);
            return;
        }

        arc = &data->ctx->arcs[bellmanData->arcIt];
        RGP_GraphPlayerOverstateArc(data, arc->id);
    }
    RGP_GRAPH_PLAYER_DELAYED_ITERATION_END
}

void RGP_GraphPlayerBellmanFordUpdate(RGP_GraphPlayerData_t* data)
{
    RGP_GraphPlayerSecureUpdate(data, RGP_GraphPlayerBellmanFordIterate);
}

void RGP_GraphPlayerBellmanFordShutdown(RGP_GraphPlayerData_t* data)
{
    if(data->defaults.onEndCallback)
    {
        data->defaults.onEndCallback(data);
    }

    RGP_GraphPlayerBellmanFordDestroyData(data);
}
