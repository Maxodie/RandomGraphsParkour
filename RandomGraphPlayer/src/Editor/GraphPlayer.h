#pragma once
#include "Editor/GraphData.h"

typedef void (*RGP_GraphPlayerOnEnd)(void* data);
#define RGP_GRAPH_PLAYER_INFO_LEN 32
#define RGP_GRAPH_PLAYER_DELAYED_ITERATION_START\
    data->defaults.timer += RGP_GraphGetAppDeltaTime(data->ctx);\
    if(data->defaults.timer >= data->defaults.updateDelay)\
    {\
        data->defaults.timer = 0.0f;\
        RGP_GraphPlayerProcessStats(data);

#define RGP_GRAPH_PLAYER_DELAYED_ITERATION_END }

struct RGP_GraphPlayerDefaults_s
{
    RGP_GraphPlayerOnEnd onEndCallback;
    float timer;
    float updateDelay;
    Bool isPlayerMarkedAsGarbage;
};

struct RGP_GraphPlayerData_s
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
    char additionalInfo[RGP_GRAPH_PLAYER_INFO_LEN];
    char name[RGP_GRAPH_PLAYER_INFO_LEN];

    RGP_GraphPlayerDefaults_t defaults;
    void* userData;
};

typedef struct RGP_GraphPlayerInfo_s
{
    RGP_EditorScene_t* scene;
    const ILDA_vector3f* defaultArcColor;
    const ILDA_vector3f* markedArcColor;
    const ILDA_vector3f* defaultPointColor;
    const ILDA_vector3f* currentItPointColor;
    RGP_GraphPlayerOnEnd onEndCallback;
    char name[RGP_GRAPH_PLAYER_INFO_LEN];
    float updateDelay;
} RGP_GraphPlayerInfo_t;

RGP_GraphPlayerData_t* RGP_GraphPlayerCreate(RGP_EditorScene_t* ctx);
void RGP_GraphPlayerDestroy(RGP_GraphPlayerData_t* data);

void RGP_GraphPlayerSetupWorker(RGP_GraphPlayerData_t* parkour,
        RGP_RoutineFunc_t init, RGP_RoutineFunc_t update, RGP_RoutineFunc_t shutdown);
void RGP_GraphPlayerDisposeWorker(RGP_GraphPlayerData_t* data);
void RGP_GraphPlayerDisposeAllWorker(RGP_EditorScene_t* scene);

void RGP_GraphPlayerMarkAsFinished(RGP_GraphPlayerData_t* data);

void RGP_GraphPlayerInit(RGP_GraphPlayerData_t* data, RGP_GraphPlayerInfo_t* info, void* userData);
void RGP_GraphPlayerShutdown(RGP_GraphPlayerData_t* data);

//if id == RGP_GRAPH_INVALID_ID then only return currentIt point id, otherwise set the currentId point id and return it, has active ctx modifications
RGP_GraphPointID_t RGP_GraphPlayerCurrentIt(RGP_GraphPlayerData_t* data, RGP_GraphPointID_t id);
RGP_GraphPointMark_t* RGP_GraphPlayerGetMarks(RGP_GraphPlayerData_t* data);

void RGP_GraphPlayerProcessStats(RGP_GraphPlayerData_t* data);
void RGP_GraphPlayerSecureUpdate(RGP_GraphPlayerData_t* data, void (*updateCallback)(RGP_GraphPlayerData_t*));

void RGP_GraphPlayerOverstateArc(RGP_GraphPlayerData_t* data, RGP_GraphArcID_t id);
void RGP_GraphPlayerOverstateArcByPoints(RGP_GraphPlayerData_t* data, RGP_GraphPointID_t pointA, RGP_GraphPointID_t pointB);
void RGP_GraphPlayerUnderstateArc(RGP_GraphPlayerData_t* data, RGP_GraphArcID_t id);
void RGP_GraphPlayerUnderstateArcByPoints(RGP_GraphPlayerData_t* data, RGP_GraphPointID_t pointA, RGP_GraphPointID_t pointB);
