#include "Editor/GraphParkour.h"
#include "Editor/GraphData.h"

RGP_GraphParkourData_t* RGP_GraphParkourCreate(RGP_EditorScene_t* ctx)
{
    RGP_ASSERT(ctx != NULL, "ctx must not be NULL");

    int32_t id = RGP_ListAddUb(ctx->currentParkours);
    RGP_GraphParkourData_t* data = &ctx->currentParkours[id];
    data->currentP = -1;
    data->ctx = ctx;

    RGP_LOG_SUCCESS("Parkour created");
    return data;
}

void RGP_GraphParkourDestroy(RGP_GraphParkourData_t* data)
{
    RGP_ASSERT(data != NULL, "data should not be NULL");

    int32_t id = RGP_GraphParkourQueryItByID(data->ctx, data->id);
    RGP_ListRemoveAt(data->ctx->currentParkours, id, 1);

    RGP_LOG_SUCCESS("Parkour destroyed");
}

void RGP_GraphParkourSetupWorker(RGP_GraphParkourData_t* parkour,
        RGP_RoutineFunc_t init, RGP_RoutineFunc_t update, RGP_RoutineFunc_t shutdown)
{
    RGP_ASSERT(parkour != NULL, "parkour should not be NULL");

    RGP_ApplicationWorkerInfo_t task =
    {
        .data = parkour,
        .initCallback = init,
        .updateCallback = update,
        .shutdownCallback = shutdown,
        .needsThread = 1,
    };
    parkour->id = RGP_AppAddWorker(parkour->ctx->app, &task);
}

void RGP_GraphParkourDisposeWorker(RGP_GraphParkourData_t* parkour)
{
    RGP_ASSERT(parkour != NULL, "parkour must not be NULL");
    RGP_ASSERT(parkour->ctx != NULL, "current parkour ctx must not be NULL");
    parkour->defaults.isParkourMarkedAsGarbage = 1;
    if(RGP_AppQueryWorkerItByID(parkour->ctx->app, parkour->id) != SIZE_MAX)
    {
        RGP_AppRemoveWorker(parkour->ctx->app, parkour->id);
    }
}

void RGP_GraphParkourInit(const RGP_EditorScene_t* scene, RGP_GraphParkourData_t* data,
        const ILDA_vector3f* markedColor, const ILDA_vector3f* defaultPointColor, const ILDA_vector3f* currentItPointColor,
        RGP_GraphParkourOnEnd onEndCallback, float updateDelay, void* userData)
{
    RGP_ASSERT(scene != NULL, "scene must not be NULL");

    data->marks = RGP_GraphGenerateMarksList(scene);
    data->markedColor = *markedColor;
    data->defaultPointColor = *defaultPointColor;
    data->currentItPointColor = *currentItPointColor;
    data->defaults = (RGP_GraphParkourDefaults_t){ .updateDelay = updateDelay, .isParkourMarkedAsGarbage = 0, .onEndCallback = onEndCallback };
    data->parkourData = userData;
}

void RGP_GraphParkourShutdown(RGP_GraphParkourData_t* data)
{
    RGP_ASSERT(data != NULL, "data must not be NULL");

    RGP_GraphClearMarksList(data->marks);
}

RGP_GraphPointID_t RGP_GraphParkourCurrentIt(RGP_GraphParkourData_t* data, RGP_GraphPointID_t id)
{
    RGP_ASSERT(data != NULL, "data must not be NULL");

    if(id >= 0)
    {
        if(data->currentP >= 0)
        {
            RGP_GraphPoint_t* point = RGP_GraphGetPointByID(data->ctx, data->currentP);
            point->color = data->defaultPointColor;
        }

        data->currentP = id;

        RGP_GraphPoint_t* newPoint = RGP_GraphGetPointByID(data->ctx, data->currentP);
        newPoint->color = data->currentItPointColor;
    }

    return data->currentP;
}

RGP_GraphPointMark_t* RGP_GraphParkourGetMarks(RGP_GraphParkourData_t* data)
{
    RGP_ASSERT(data != NULL, "data must not be NULL");
    return data->marks;
}

void RGP_GraphParkourSecureUpdate(RGP_GraphParkourData_t* data, void (*updateCallback)(RGP_GraphParkourData_t*))
{
    sem_wait(&data->ctx->graphSem);

    if(!data->defaults.isParkourMarkedAsGarbage)
    {
        updateCallback(data);
    }

    sem_post(&data->ctx->graphSem);
}

void RGP_GraphParkourMarkPoint(const RGP_EditorScene_t* scene, RGP_GraphParkourData_t* data, RGP_GraphPointID_t pointA, RGP_GraphPointID_t pointB)
{
    RGP_ASSERT(scene != NULL, "scene must not be NULL");
    RGP_ASSERT(data != NULL, "data must not be NULL");
    RGP_ASSERT(RGP_GraphGetPointByID(scene, pointA) != NULL, "pointA must not be invalid");
    RGP_ASSERT(RGP_GraphGetPointByID(scene, pointB) != NULL, "pointB must not be invalid");

    RGP_GraphPoint_t* a = RGP_GraphGetPointByID(scene, pointA);

    for(int32_t i = 0; i < a->nextCount; ++i)
    {
        RGP_GraphArc_t* arc = RGP_GraphGetArcByID(scene, a->nexts[i]);
        if(arc->end == pointB)
        {
            arc->color = data->markedColor;
            return;
        }
    }
}
