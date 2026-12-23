#include "Editor/GraphParkour.h"
#include "Editor/GraphData.h"

RGP_GraphParkourData_t* RGP_GraphParkourCreate(RGP_EditorScene_t* ctx)
{
    RGP_ASSERT(ctx != NULL, "ctx must not be NULL");

    RGP_GraphParkourData_t* data = malloc(sizeof(*data));

    RGP_ListAddCpy(ctx->currentParkours, &data);

    RGP_LOG_SUCCESS("Parkour created");
    return data;
}

void RGP_GraphParkourDestroy(RGP_GraphParkourData_t* data)
{
    RGP_ASSERT(data != NULL, "data should not be NULL");
    RGP_EditorScene_t* ctx = data->ctx;
    pthread_mutex_lock(&ctx->graphMtx);

    int32_t id = RGP_GraphParkourQueryItByID(ctx, data->id);
    RGP_ListRemoveAt(ctx->currentParkours, id, 1);
    free(data);

    pthread_mutex_unlock(&ctx->graphMtx);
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

void RGP_GraphParkourDisposeWorker(RGP_GraphParkourData_t* data)
{
    RGP_ASSERT(data != NULL, "data must not be NULL");
    RGP_ASSERT(data->ctx != NULL, "current data ctx must not be NULL");

    data->defaults.isParkourMarkedAsGarbage = 1;
    if(RGP_AppQueryWorkerItByID(data->ctx->app, data->id) != RGP_APP_INVALID_ID)
    {
        RGP_AppRemoveWorker(data->ctx->app, data->id);
    }
}

void RGP_GraphParkourDisposeAllWorker(RGP_EditorScene_t* scene)
{
    RGP_ASSERT(scene != NULL, "scene must not be NULL");

    int32_t parkourCount = RGP_ListGetCount(scene->currentParkours);
    for(int32_t i = 0; i < parkourCount; ++i)
    {
        RGP_GraphParkourDisposeWorker(scene->currentParkours[i]);
    }
}

void RGP_GraphParkourMarkAsFinished(RGP_GraphParkourData_t* data)
{
    RGP_ASSERT(data != NULL, "data must not be NULL");
    data->defaults.isParkourMarkedAsGarbage = 1;
}

void RGP_GraphParkourInit(RGP_GraphParkourData_t* data, RGP_GraphParkourInfo_t* info, void* userData)
{
    RGP_ASSERT(data != NULL, "data must not be NULL");
    RGP_ASSERT(info != NULL, "info must not be NULL");

    data->marks = RGP_GraphGenerateMarksList(info->scene);
    data->ctx = info->scene;
    data->currentP = RGP_GRAPH_INVALID_ID;
    data->itCount = 0;
    data->defaultArcColor = *info->defaultArcColor;
    data->markedArcColor = *info->markedArcColor;
    data->defaultPointColor = *info->defaultPointColor;
    data->currentItPointColor = *info->currentItPointColor;
    data->defaults = (RGP_GraphParkourDefaults_t){ .updateDelay = info->updateDelay, .isParkourMarkedAsGarbage = 0, .onEndCallback = info->onEndCallback };
    data->parkourData = userData;
    strcpy(data->name, info->name);
}

void RGP_GraphParkourShutdown(RGP_GraphParkourData_t* data)
{
    RGP_ASSERT(data != NULL, "data must not be NULL");

    RGP_GraphClearMarksList(data->marks);
}

RGP_GraphPointID_t RGP_GraphParkourCurrentIt(RGP_GraphParkourData_t* data, RGP_GraphPointID_t id)
{
    RGP_ASSERT(data != NULL, "data must not be NULL");
    if(id == RGP_GRAPH_INVALID_ID)
    {
        return data->currentP;
    }

    if(data->currentP != RGP_GRAPH_INVALID_ID)
    {
        RGP_GraphPoint_t* point = RGP_GraphGetPointByID(data->ctx, data->currentP);
        point->color = data->defaultPointColor;
    }

    data->currentP = id;

    RGP_GraphPoint_t* newPoint = RGP_GraphGetPointByID(data->ctx, data->currentP);
    newPoint->color = data->currentItPointColor;

    return data->currentP;
}

RGP_GraphPointMark_t* RGP_GraphParkourGetMarks(RGP_GraphParkourData_t* data)
{
    RGP_ASSERT(data != NULL, "data must not be NULL");
    return data->marks;
}

void RGP_GraphParkourProcessStats(RGP_GraphParkourData_t* data)
{
    RGP_ASSERT(data != NULL, "data must not be NULL");
    ++data->itCount;
}

void RGP_GraphParkourSecureUpdate(RGP_GraphParkourData_t* data, void (*updateCallback)(RGP_GraphParkourData_t*))
{
    RGP_ASSERT(data != NULL, "data must not be NULL");
    RGP_ASSERT(data->ctx != NULL, "data ctx must not be NULL");

    if(!data->defaults.isParkourMarkedAsGarbage)
    {
        updateCallback(data);
    }
}

void RGP_GraphParkourOverstateArc(RGP_GraphParkourData_t* data, RGP_GraphArcID_t id)
{
    RGP_ASSERT(data != NULL, "data must not be NULL");
    RGP_ASSERT(data->ctx != NULL, "data ctx must not be NULL");
    RGP_ASSERT(id != RGP_GRAPH_INVALID_ID && RGP_GraphGetArcByID(data->ctx, id) != NULL, "arc must not be invalid");

    RGP_GraphArc_t* arc = RGP_GraphGetArcByID(data->ctx, id);
    arc->color = data->markedArcColor;
}

void RGP_GraphParkourOverstateArcByPoints(RGP_GraphParkourData_t* data, RGP_GraphPointID_t pointA, RGP_GraphPointID_t pointB)
{
    RGP_ASSERT(data != NULL, "data must not be NULL");
    RGP_ASSERT(data->ctx != NULL, "data ctx must not be NULL");
    RGP_ASSERT(RGP_GraphGetPointByID(data->ctx, pointA) != NULL, "pointA must not be invalid");
    RGP_ASSERT(RGP_GraphGetPointByID(data->ctx, pointB) != NULL, "pointB must not be invalid");

    RGP_GraphPoint_t* a = RGP_GraphGetPointByID(data->ctx, pointA);

    for(int32_t i = 0; i < a->nextCount; ++i)
    {
        RGP_GraphArc_t* arc = RGP_GraphGetArcByID(data->ctx, a->nexts[i]);
        if(arc->end == pointB)
        {
            arc->color = data->markedArcColor;
            return;
        }
    }
}

void RGP_GraphParkourUnderstateArc(RGP_GraphParkourData_t* data, RGP_GraphArcID_t id)
{
    RGP_ASSERT(data != NULL, "data must not be NULL");
    RGP_ASSERT(data->ctx != NULL, "data ctx must not be NULL");
    RGP_ASSERT(id != RGP_GRAPH_INVALID_ID && RGP_GraphGetArcByID(data->ctx, id) != NULL, "arc must not be invalid");

    RGP_GraphArc_t* arc = RGP_GraphGetArcByID(data->ctx, id);
    arc->color = data->defaultArcColor;
}

void RGP_GraphParkourUnderstateArcByPoints(RGP_GraphParkourData_t* data, RGP_GraphPointID_t pointA, RGP_GraphPointID_t pointB)
{
    RGP_ASSERT(data != NULL, "data must not be NULL");
    RGP_ASSERT(data->ctx != NULL, "data ctx must not be NULL");
    RGP_ASSERT(RGP_GraphGetPointByID(data->ctx, pointA) != NULL, "pointA must not be invalid");
    RGP_ASSERT(RGP_GraphGetPointByID(data->ctx, pointB) != NULL, "pointB must not be invalid");

    RGP_GraphPoint_t* a = RGP_GraphGetPointByID(data->ctx, pointA);

    for(int32_t i = 0; i < a->nextCount; ++i)
    {
        RGP_GraphArc_t* arc = RGP_GraphGetArcByID(data->ctx, a->nexts[i]);
        if(arc->end == pointB)
        {
            arc->color = data->defaultArcColor;
            return;
        }
    }
}
