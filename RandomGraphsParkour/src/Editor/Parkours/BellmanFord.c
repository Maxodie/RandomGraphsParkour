#include "Editor/Parkours/BellmanFord.h"
#include "Editor/GraphData.h"

struct RGP_GraphBellmanFordData_s
{
    //both value populated at the end of the parkour
    RGP_GraphPointID_t* shortestPointPath;
    RGP_GraphArcID_t* shortestArcPath;

    int32_t* shortestDist;//id order based on the order of the graph at initialisation time
    RGP_GraphPointID_t* shortestPred;//id order based on the order of the graph at initialisation time
    int32_t pointIt;
    int32_t arcIt;
};

void RGP_GraphParkourStartBellmanFord(RGP_EditorScene_t* scene,
        const ILDA_vector3f* defaultArcColor, const ILDA_vector3f* markedArcColor, const ILDA_vector3f* defaultPointColor, const ILDA_vector3f* currentItPointColor,
        RGP_GraphParkourOnEnd onEndCallback, float updateDelay)
{
    RGP_GraphParkourData_t* data = RGP_GraphParkourBellmanFordCreateData(scene, defaultArcColor, markedArcColor, defaultPointColor, currentItPointColor, (RGP_GraphParkourOnEnd)onEndCallback, updateDelay);

    RGP_GraphParkourSetupWorker(
            data,
            (RGP_RoutineFunc_t)RGP_GraphParkourBellmanFordInit,
            (RGP_RoutineFunc_t)RGP_GraphParkourBellmanFordUpdate,
            (RGP_RoutineFunc_t)RGP_GraphParkourBellmanFordShutdown
        );
}

void RGP_GraphParkourStopBellmanFord(RGP_GraphParkourData_t* data)
{
    RGP_GraphParkourDisposeWorker(data);
}

RGP_GraphParkourData_t* RGP_GraphParkourBellmanFordCreateData(RGP_EditorScene_t* scene,
        const ILDA_vector3f* defaultArcColor, const ILDA_vector3f* markedArcColor, const ILDA_vector3f* defaultPointColor, const ILDA_vector3f* currentItPointColor,
        RGP_GraphParkourOnEnd onEndCallback, float updateDelay)
{
    RGP_GraphBellmanFordData_t* data = malloc(sizeof(*data));
    RGP_ASSERT(data != NULL, "failed to allocate data for parkour");

    RGP_GraphParkourData_t* parkour = RGP_GraphParkourCreate(scene);
    data->shortestPointPath = RGP_ListInit(scene->pointCount, *data->shortestPointPath);
    data->shortestArcPath = RGP_ListInit(scene->arcCount, *data->shortestArcPath);
    data->shortestDist = RGP_ListInit(scene->pointCount, *data->shortestDist);
    data->shortestPred = RGP_ListInit(scene->pointCount, *data->shortestPred);
    data->pointIt = 0;
    data->arcIt = 0;

    RGP_GraphParkourInit(scene, parkour, defaultArcColor, markedArcColor, defaultPointColor, currentItPointColor, onEndCallback, updateDelay, data);

    return parkour;
}

void RGP_GraphParkourBellmanFordDestroyData(RGP_GraphParkourData_t* data)
{
    RGP_ASSERT(data != NULL, "data should not be NULL");

    RGP_GraphBellmanFordData_t* bellmanData = data->parkourData;
    RGP_ListDelete(bellmanData->shortestPred);
    RGP_ListDelete(bellmanData->shortestDist);
    RGP_ListDelete(bellmanData->shortestArcPath);
    RGP_ListDelete(bellmanData->shortestPointPath);

    RGP_GraphParkourShutdown(data);

    free(bellmanData);

    RGP_GraphParkourDestroy(data);
}

void RGP_GraphParkourBellmanFordInit(RGP_GraphParkourData_t* data)
{
    RGP_GraphPoint_t* startPoint = &data->ctx->graphPoints[0];
    RGP_ASSERT(startPoint != NULL, "failed to retreive the first point");

    RGP_GraphBellmanFordData_t* bellmanData = data->parkourData;

    static const int32_t maxDist = INT32_MAX;
    static const int32_t invalidID = RGP_GRAPH_INVALID_ID;
    for(int32_t i = 0; i < data->ctx->pointCount; ++i)
    {
        RGP_ListAddCpy(bellmanData->shortestDist, &maxDist);
        RGP_ListAddCpy(bellmanData->shortestPred, &invalidID);
    }

    bellmanData->shortestDist[0] = 0;
    bellmanData->pointIt = 1;
    RGP_GraphParkourCurrentIt(data, startPoint->id);
}

static void RGP_GraphParkourBellmanFordIterate(RGP_GraphParkourData_t* data)
{
    data->defaults.timer += RGP_GraphGetAppDeltaTime(data->ctx);
    if(data->defaults.timer >= data->defaults.updateDelay)
    {
        data->defaults.timer = 0.0f;

        RGP_GraphBellmanFordData_t* bellmanData = data->parkourData;

        if(bellmanData->arcIt * bellmanData->pointIt >= (data->ctx->pointCount - 1) * (data->ctx->arcCount - 1))
        {
            RGP_GraphParkourStopBellmanFord(data);
        }

        RGP_GraphPointID_t currentIt = RGP_GraphParkourCurrentIt(data, -1);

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
                    RGP_GraphParkourUnderstateArcByPoints(data, bellmanData->shortestPred[endIt], arc->end);
                }

                RGP_GraphParkourOverstateArc(data, arc->id);
                bellmanData->shortestDist[endIt] = dist;
                bellmanData->shortestPred[endIt] = arc->start;
            }
            else if(bellmanData->shortestPred[endIt] != arc->start)
            {
                RGP_GraphParkourUnderstateArc(data, arc->id);
            }
        }
        else
        {
            RGP_GraphParkourUnderstateArc(data, arc->id);
        }

        ++bellmanData->arcIt;
        if(bellmanData->arcIt == data->ctx->arcCount)
        {
            bellmanData->arcIt = 0;
            RGP_GraphParkourCurrentIt(data, data->ctx->graphPoints[bellmanData->pointIt].id);
            ++bellmanData->pointIt;
        }

        arc = &data->ctx->arcs[bellmanData->arcIt];
        RGP_GraphParkourOverstateArc(data, arc->id);
    }
}

void RGP_GraphParkourBellmanFordUpdate(RGP_GraphParkourData_t* data)
{
    RGP_GraphParkourSecureUpdate(data, RGP_GraphParkourBellmanFordIterate);
}

void RGP_GraphParkourBellmanFordShutdown(RGP_GraphParkourData_t* data)
{
    if(data->defaults.onEndCallback)
    {
        data->defaults.onEndCallback(data);
    }

    RGP_GraphParkourBellmanFordDestroyData(data);
}
