#pragma once
#include "Editor/GraphData.h"

typedef void (*RGP_GraphParkourOnEnd)(void* data);
#define RGP_GRAPH_PARKOUR_NAME_LEN 32
#define RGP_GRAPH_PARKOUR_DELAYED_ITERATION_START\
    data->defaults.timer += RGP_GraphGetAppDeltaTime(data->ctx);\
    if(data->defaults.timer >= data->defaults.updateDelay)\
    {\
        data->defaults.timer = 0.0f;\
        RGP_GraphParkourProcessStats(data);

#define RGP_GRAPH_PARKOUR_DELAYED_ITERATION_END }

struct RGP_GraphParkourDefaults_s
{
    RGP_GraphParkourOnEnd onEndCallback;
    float timer;
    float updateDelay;
    Bool isParkourMarkedAsGarbage;
};

struct RGP_GraphParkourData_s
{
    RGP_AppWorkerID id;
    RGP_EditorScene_t* ctx;
    RGP_GraphPointID_t currentP;
    int32_t itCount;
    ILDA_vector3f defaultPointColor;
    ILDA_vector3f currentItPointColor;
    RGP_GraphPointMark_t* marks;
    ILDA_vector3f markedArcColor;
    ILDA_vector3f defaultArcColor;
    char name[RGP_GRAPH_PARKOUR_NAME_LEN];

    RGP_GraphParkourDefaults_t defaults;
    void* parkourData;
};

typedef struct RGP_GraphParkourInfo_s
{
    RGP_EditorScene_t* scene;
    const ILDA_vector3f* defaultArcColor;
    const ILDA_vector3f* markedArcColor;
    const ILDA_vector3f* defaultPointColor;
    const ILDA_vector3f* currentItPointColor;
    RGP_GraphParkourOnEnd onEndCallback;
    char name[RGP_GRAPH_PARKOUR_NAME_LEN];
    float updateDelay;
} RGP_GraphParkourInfo_t;

RGP_GraphParkourData_t* RGP_GraphParkourCreate(RGP_EditorScene_t* ctx);
void RGP_GraphParkourDestroy(RGP_GraphParkourData_t* data);

void RGP_GraphParkourSetupWorker(RGP_GraphParkourData_t* parkour,
        RGP_RoutineFunc_t init, RGP_RoutineFunc_t update, RGP_RoutineFunc_t shutdown);
void RGP_GraphParkourDisposeWorker(RGP_GraphParkourData_t* data);
void RGP_GraphParkourDisposeAllWorker(RGP_EditorScene_t* scene);

void RGP_GraphParkourMarkAsFinished(RGP_GraphParkourData_t* data);

void RGP_GraphParkourInit(RGP_GraphParkourData_t* data, RGP_GraphParkourInfo_t* info, void* userData);
void RGP_GraphParkourShutdown(RGP_GraphParkourData_t* data);

//if id == RGP_GRAPH_INVALID_ID then only return currentIt point id, otherwise set the currentId point id and return it, has active ctx modifications
RGP_GraphPointID_t RGP_GraphParkourCurrentIt(RGP_GraphParkourData_t* data, RGP_GraphPointID_t id);
RGP_GraphPointMark_t* RGP_GraphParkourGetMarks(RGP_GraphParkourData_t* data);

void RGP_GraphParkourProcessStats(RGP_GraphParkourData_t* data);
void RGP_GraphParkourSecureUpdate(RGP_GraphParkourData_t* data, void (*updateCallback)(RGP_GraphParkourData_t*));

void RGP_GraphParkourOverstateArc(RGP_GraphParkourData_t* data, RGP_GraphArcID_t id);
void RGP_GraphParkourOverstateArcByPoints(RGP_GraphParkourData_t* data, RGP_GraphPointID_t pointA, RGP_GraphPointID_t pointB);
void RGP_GraphParkourUnderstateArc(RGP_GraphParkourData_t* data, RGP_GraphArcID_t id);
void RGP_GraphParkourUnderstateArcByPoints(RGP_GraphParkourData_t* data, RGP_GraphPointID_t pointA, RGP_GraphPointID_t pointB);
