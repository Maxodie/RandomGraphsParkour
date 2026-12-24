#include "Editor/GraphPlayer.h"
#include "Editor/GraphData.h"

RGP_GraphPlayerData_t* RGP_GraphPlayerCreate(RGP_EditorScene_t* ctx)
{
    RGP_ASSERT(ctx != NULL, "ctx must not be NULL");

    RGP_GraphPlayerData_t* data = malloc(sizeof(*data));

    RGP_ListAddCpy(ctx->currentPlayers, &data);

    RGP_LOG_SUCCESS("Player created");
    return data;
}

void RGP_GraphPlayerDestroy(RGP_GraphPlayerData_t* data)
{
    RGP_ASSERT(data != NULL, "data should not be NULL");
    RGP_EditorScene_t* ctx = data->ctx;
    pthread_mutex_lock(&ctx->graphMtx);

    int32_t id = RGP_GraphPlayerQueryItByID(ctx, data->id);
    RGP_ListRemoveAt(ctx->currentPlayers, id, 1);
    free(data);

    pthread_mutex_unlock(&ctx->graphMtx);
    RGP_LOG_SUCCESS("Player destroyed");
}

void RGP_GraphPlayerSetupWorker(RGP_GraphPlayerData_t* parkour,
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

void RGP_GraphPlayerDisposeWorker(RGP_GraphPlayerData_t* data)
{
    RGP_ASSERT(data != NULL, "data must not be NULL");
    RGP_ASSERT(data->ctx != NULL, "current data ctx must not be NULL");

    data->defaults.isPlayerMarkedAsGarbage = 1;
    if(RGP_AppQueryWorkerItByID(data->ctx->app, data->id) != RGP_APP_INVALID_ID)
    {
        RGP_AppRemoveWorker(data->ctx->app, data->id);
    }
}

void RGP_GraphPlayerDisposeAllWorker(RGP_EditorScene_t* scene)
{
    RGP_ASSERT(scene != NULL, "scene must not be NULL");

    int32_t parkourCount = RGP_ListGetCount(scene->currentPlayers);
    for(int32_t i = 0; i < parkourCount; ++i)
    {
        RGP_GraphPlayerDisposeWorker(scene->currentPlayers[i]);
    }
}

void RGP_GraphPlayerMarkAsFinished(RGP_GraphPlayerData_t* data)
{
    RGP_ASSERT(data != NULL, "data must not be NULL");
    data->defaults.isPlayerMarkedAsGarbage = 1;
}

void RGP_GraphPlayerInit(RGP_GraphPlayerData_t* data, RGP_GraphPlayerInfo_t* info, void* userData)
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
    data->defaults = (RGP_GraphPlayerDefaults_t){ .updateDelay = info->updateDelay, .isPlayerMarkedAsGarbage = 0, .onEndCallback = info->onEndCallback };
    data->userData = userData;
    strcpy(data->name, info->name);
    strcpy(data->additionalInfo, "");
}

void RGP_GraphPlayerShutdown(RGP_GraphPlayerData_t* data)
{
    RGP_ASSERT(data != NULL, "data must not be NULL");

    RGP_GraphClearMarksList(data->marks);
}

RGP_GraphPointID_t RGP_GraphPlayerCurrentIt(RGP_GraphPlayerData_t* data, RGP_GraphPointID_t id)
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

RGP_GraphPointMark_t* RGP_GraphPlayerGetMarks(RGP_GraphPlayerData_t* data)
{
    RGP_ASSERT(data != NULL, "data must not be NULL");
    return data->marks;
}

void RGP_GraphPlayerProcessStats(RGP_GraphPlayerData_t* data)
{
    RGP_ASSERT(data != NULL, "data must not be NULL");
    ++data->itCount;
}

void RGP_GraphPlayerSecureUpdate(RGP_GraphPlayerData_t* data, void (*updateCallback)(RGP_GraphPlayerData_t*))
{
    RGP_ASSERT(data != NULL, "data must not be NULL");
    RGP_ASSERT(data->ctx != NULL, "data ctx must not be NULL");

    if(!data->defaults.isPlayerMarkedAsGarbage)
    {
        updateCallback(data);
    }
}

void RGP_GraphPlayerOverstateArc(RGP_GraphPlayerData_t* data, RGP_GraphArcID_t id)
{
    RGP_ASSERT(data != NULL, "data must not be NULL");
    RGP_ASSERT(data->ctx != NULL, "data ctx must not be NULL");
    RGP_ASSERT(id != RGP_GRAPH_INVALID_ID && RGP_GraphGetArcByID(data->ctx, id) != NULL, "arc must not be invalid");

    RGP_GraphArc_t* arc = RGP_GraphGetArcByID(data->ctx, id);
    arc->color = data->markedArcColor;
}

void RGP_GraphPlayerOverstateArcByPoints(RGP_GraphPlayerData_t* data, RGP_GraphPointID_t pointA, RGP_GraphPointID_t pointB)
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

void RGP_GraphPlayerUnderstateArc(RGP_GraphPlayerData_t* data, RGP_GraphArcID_t id)
{
    RGP_ASSERT(data != NULL, "data must not be NULL");
    RGP_ASSERT(data->ctx != NULL, "data ctx must not be NULL");
    RGP_ASSERT(id != RGP_GRAPH_INVALID_ID && RGP_GraphGetArcByID(data->ctx, id) != NULL, "arc must not be invalid");

    RGP_GraphArc_t* arc = RGP_GraphGetArcByID(data->ctx, id);
    arc->color = data->defaultArcColor;
}

void RGP_GraphPlayerUnderstateArcByPoints(RGP_GraphPlayerData_t* data, RGP_GraphPointID_t pointA, RGP_GraphPointID_t pointB)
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
