#include "Editor/Parkours/BasicDFS.h"
#include "Editor/GraphData.h"

struct RGP_GraphDfsData_s
{
    RGP_EditorScene_t* ctx;
    RGP_GraphParkourData_t* parkour;
    RGP_GraphParkourDefaults_t defaults;
    RGP_GraphArcID_t* stack;
};

void RGP_GraphParkourStartDfs(RGP_EditorScene_t* scene, const ILDA_vector3f* markedColor, RGP_GraphParkourOnEnd onEndCallback, float updateDelay)
{
    RGP_GraphDfsData_t* data = RGP_GraphParkourDfsCreateData(scene, markedColor, (RGP_GraphParkourOnEnd)onEndCallback, updateDelay);
    RGP_ApplicationWorkerInfo_t task =
    {
        .data = data,
        .initCallback = (RGP_RoutineFunc_t)RGP_GraphParkourDfsInit,
        .updateCallback = (RGP_RoutineFunc_t)RGP_GraphParkourDfsUpdate,
        .shutdownCallback = (RGP_RoutineFunc_t)RGP_GraphParkourDfsShutdown,
        .needsThread = 1,
    };
    RGP_GraphSetupParkourWorker(scene, RGP_AppAddWorker(scene->app, &task));
}

void RGP_GraphParkourStopDfs(RGP_EditorScene_t* scene)
{
    RGP_GraphDisposeParkourWorker(scene);
}

RGP_GraphDfsData_t* RGP_GraphParkourDfsCreateData(RGP_EditorScene_t* scene, const ILDA_vector3f* markedColor, RGP_GraphParkourOnEnd onEndCallback, float updateDelay)
{
    RGP_GraphDfsData_t* data = malloc(sizeof(*data));
    RGP_ASSERT(data != NULL, "failed to allocate data for parkour");

    data->ctx = scene;
    data->defaults.onEndCallback = onEndCallback;
    data->parkour = RGP_GraphParkourCreate();
    data->defaults.updateDelay = updateDelay;
    data->defaults.timer = 0.0f;
    data->stack = RGP_ListInit(scene->pointCount, RGP_GraphPointID_t);

    RGP_GraphParkourInit(scene, data->parkour, markedColor);

    return data;
}

void RGP_GraphParkourDfsDestroyData(RGP_GraphDfsData_t* data)
{
    RGP_ASSERT(data != NULL, "data should not be NULL");

    RGP_GraphParkourShutdown(data->ctx, data->parkour);
    RGP_ListDelete(data->stack);
    RGP_GraphParkourDestroy(data->parkour);

    free(data);
}

void RGP_GraphParkourDfsInit(RGP_GraphDfsData_t* data)
{
    RGP_GraphPoint_t* startPoint = &data->ctx->graphPoints[0];
    RGP_ASSERT(startPoint != NULL, "failed to retreive the first point");

    if(startPoint->nextCount > 0)
    {
        RGP_ListAddCpy(data->stack, &startPoint->nexts[0]);
        RGP_GraphParkourCurrentIt(data->parkour, startPoint->id);
    }
}

void RGP_GraphParkourDfsUpdate(RGP_GraphDfsData_t* data)
{
    data->defaults.timer += 0.01f;//should implement dt
    if(data->defaults.timer >= data->defaults.updateDelay)
    {
        data->defaults.timer = 0.0f;

        size_t listCount = RGP_ListGetCount(data->stack);
        if(listCount == 0)
        {
            RGP_GraphParkourStopDfs(data->ctx);
            return;
        }

        RGP_GraphPointMark_t* marks = RGP_GraphParkourGetMarks(data->parkour);

        RGP_GraphPointID_t currentIt = RGP_GraphParkourCurrentIt(data->parkour, -1);
        RGP_GraphPointMarkPoint(marks, currentIt);

        RGP_GraphArcID_t itEnd = data->stack[listCount - 1];
        RGP_ListRemoveLast(data->stack);
        RGP_GraphArc_t* arc = RGP_GraphGetArcByID(data->ctx, itEnd);

        currentIt = RGP_GraphParkourCurrentIt(data->parkour, arc->end);


        if(RGP_GraphPointIsMarked(marks, currentIt))
        {
            return;
        }

        RGP_GraphParkourMarkPoint(data->ctx, data->parkour, arc->start, currentIt);

        RGP_GraphPoint_t* point = RGP_GraphGetPointByID(data->ctx, currentIt);
        for(int32_t i = 0; i < point->nextCount; ++i)
        {
            RGP_GraphArc_t* arc = RGP_GraphGetArcByID(data->ctx, point->nexts[i]);
            if(!RGP_GraphPointIsMarked(marks, arc->end))
            {
                RGP_ListAddCpy(data->stack, &arc->id);
            }
        }
    }
}

void RGP_GraphParkourDfsShutdown(RGP_GraphDfsData_t* data)
{
    if(data->defaults.onEndCallback)
    {
        data->defaults.onEndCallback(data);
    }

    RGP_GraphParkourDfsDestroyData(data);
}
