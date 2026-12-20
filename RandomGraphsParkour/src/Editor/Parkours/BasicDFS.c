#include "Editor/Parkours/BasicDFS.h"
#include "Editor/GraphData.h"

struct RGP_GraphDfsData_s
{
    RGP_GraphArcID_t* stack;
};

void RGP_GraphParkourStartDfs(RGP_EditorScene_t* scene, const ILDA_vector3f* markedColor, const ILDA_vector3f* defaultPointColor, const ILDA_vector3f* currentItPointColor, RGP_GraphParkourOnEnd onEndCallback, float updateDelay)
{
    RGP_GraphParkourData_t* data = RGP_GraphParkourDfsCreateData(scene, markedColor, defaultPointColor, currentItPointColor, (RGP_GraphParkourOnEnd)onEndCallback, updateDelay);
    RGP_ApplicationWorkerInfo_t task =
    {
        .data = data,
        .initCallback = (RGP_RoutineFunc_t)RGP_GraphParkourDfsInit,
        .updateCallback = (RGP_RoutineFunc_t)RGP_GraphParkourDfsUpdate,
        .shutdownCallback = (RGP_RoutineFunc_t)RGP_GraphParkourDfsShutdown,
        .needsThread = 1,
    };
    RGP_GraphSetupParkourWorker(scene, RGP_AppAddWorker(scene->app, &task), data);
}

void RGP_GraphParkourStopDfs(RGP_EditorScene_t* scene)
{
    RGP_GraphDisposeParkourWorker(scene);
}

RGP_GraphParkourData_t* RGP_GraphParkourDfsCreateData(RGP_EditorScene_t* scene,
        const ILDA_vector3f* markedColor, const ILDA_vector3f* defaultPointColor, const ILDA_vector3f* currentItPointColor,
        RGP_GraphParkourOnEnd onEndCallback, float updateDelay)
{
    RGP_GraphDfsData_t* data = malloc(sizeof(*data));
    RGP_ASSERT(data != NULL, "failed to allocate data for parkour");

    RGP_GraphParkourData_t* parkour = RGP_GraphParkourCreate(scene);
    data->stack = RGP_ListInit(scene->pointCount, RGP_GraphPointID_t);

    RGP_GraphParkourInit(scene, parkour, markedColor, defaultPointColor, currentItPointColor, onEndCallback, updateDelay, data);

    return parkour;
}

void RGP_GraphParkourDfsDestroyData(RGP_GraphParkourData_t* data)
{
    RGP_ASSERT(data != NULL, "data should not be NULL");

    RGP_GraphDfsData_t* dfsData = data->parkourData;
    RGP_ListDelete(dfsData->stack);

    RGP_GraphParkourShutdown(data);

    free(dfsData);

    RGP_GraphParkourDestroy(data);
}

void RGP_GraphParkourDfsInit(RGP_GraphParkourData_t* data)
{
    RGP_GraphPoint_t* startPoint = &data->ctx->graphPoints[0];
    RGP_ASSERT(startPoint != NULL, "failed to retreive the first point");

    RGP_GraphDfsData_t* dfsData = data->parkourData;
    for(int32_t i; i < startPoint->nextCount; ++i)
    {
        RGP_ListAddCpy(dfsData->stack, &startPoint->nexts[i]);
    }
    RGP_GraphParkourCurrentIt(data, startPoint->id);
}

static void RGP_GraphParkourDfsIterate(RGP_GraphParkourData_t* data)
{
    data->defaults.timer += 0.01f;//should implement dt
    if(data->defaults.timer >= data->defaults.updateDelay)
    {
        data->defaults.timer = 0.0f;

        RGP_GraphDfsData_t* dfsData = data->parkourData;
        size_t listCount = RGP_ListGetCount(dfsData->stack);
        if(listCount == 0)
        {
            RGP_GraphParkourStopDfs(data->ctx);
            return;
        }

        RGP_GraphPointMark_t* marks = RGP_GraphParkourGetMarks(data);

        RGP_GraphPointID_t currentIt = RGP_GraphParkourCurrentIt(data, -1);
        RGP_GraphPointMarkPoint(marks, currentIt);

        RGP_GraphArcID_t itEnd = dfsData->stack[listCount - 1];
        RGP_ListRemoveLast(dfsData->stack);
        RGP_GraphArc_t* arc = RGP_GraphGetArcByID(data->ctx, itEnd);

        currentIt = RGP_GraphParkourCurrentIt(data, arc->end);

        if(RGP_GraphPointIsMarked(marks, currentIt))
        {
            return;
        }

        RGP_GraphParkourMarkPoint(data->ctx, data, arc->start, currentIt);

        RGP_GraphPoint_t* point = RGP_GraphGetPointByID(data->ctx, currentIt);
        for(int32_t i = 0; i < point->nextCount; ++i)
        {
            RGP_GraphArc_t* arc = RGP_GraphGetArcByID(data->ctx, point->nexts[i]);
            if(!RGP_GraphPointIsMarked(marks, arc->end))
            {
                RGP_ListAddCpy(dfsData->stack, &arc->id);
            }
        }
    }
}

void RGP_GraphParkourDfsUpdate(RGP_GraphParkourData_t* data)
{
    RGP_GraphParkourSecureUpdate(data, RGP_GraphParkourDfsIterate);
}

void RGP_GraphParkourDfsShutdown(RGP_GraphParkourData_t* data)
{
    if(data->defaults.onEndCallback)
    {
        data->defaults.onEndCallback(data);
    }

    RGP_GraphParkourDfsDestroyData(data);
}
