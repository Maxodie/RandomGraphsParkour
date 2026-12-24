#pragma once
#include "Application.h"

typedef struct RGP_GraphPointMark_s RGP_GraphPointMark_t;
typedef struct RGP_GraphArc_s RGP_GraphArc_t;
typedef struct RGP_GraphPoint_s RGP_GraphPoint_t;
#define RGP_GRAPH_POINT_VALUE_SIZE (4)
typedef int32_t RGP_GraphPointID_t;
typedef int32_t RGP_GraphArcID_t;

#define RGP_GRAPH_INVALID_ID (-1)

struct RGP_GraphPointMark_s
{
    RGP_GraphPointID_t id;
    Bool isMarked;
};

struct RGP_GraphPoint_s
{
    RGP_GraphPointID_t id;
    ILDA_vector3f position;
    ILDA_vector3f color;
    RGP_GraphArcID_t* nexts;
    int32_t nextCount;
    char value[RGP_GRAPH_POINT_VALUE_SIZE];
};

struct RGP_GraphArc_s
{
    RGP_GraphPointID_t start;
    RGP_GraphPointID_t end;
    int32_t valueA;
    int32_t valueB;
    ILDA_vector3f color;
    RGP_GraphArcID_t id;
    Bool isDirected;
    Bool isWeigthed;
};

typedef struct RGP_EditorScene_s
{
    RGP_Application_t* app;
    RGP_GraphPoint_t* graphPoints;
    RGP_GraphArc_t* arcs;
    int32_t pointCount;
    int32_t arcCount;

    RGP_2DCamera_t cam;
    size_t drawCallStatAmount;
    ILDA_vector2d lastMouseDelta;
    Bool isRunning;
    Bool mouseBtn[2];
    const char padding[1];
    float arcProb;
    float playerUpdateDelay;

    ILDA_vector3f defaultArcColor;
    ILDA_vector3f markedArcColor;
    ILDA_vector3f defaultPointColor;
    ILDA_vector3f currentPointItColor;

    pthread_mutex_t graphMtx;
    RGP_GraphPlayerData_t** currentPlayers;
} RGP_EditorScene_t;

void RGP_GraphProcessGeneration(RGP_EditorScene_t* scene);
void RGP_GraphProcessDestruction(RGP_EditorScene_t* scene);

void RGP_GraphResetPlayers(RGP_EditorScene_t* scene);
void RGP_GraphResetColor(RGP_EditorScene_t* scene);

void RGP_GraphFindShortestPath(RGP_EditorScene_t* scene, RGP_GraphPointID_t* shortestPred, RGP_GraphPointID_t* outList, RGP_GraphPointID_t target);

RGP_GraphArc_t* RGP_GraphGetArcFromAToB(const RGP_EditorScene_t* scene, RGP_GraphPointID_t a, RGP_GraphPointID_t b);
RGP_GraphPoint_t* RGP_GraphGetPointByID(const RGP_EditorScene_t* scene, RGP_GraphPointID_t id);
int32_t RGP_GraphGetPointItByID(const RGP_EditorScene_t* scene, RGP_GraphPointID_t id);
RGP_GraphArc_t* RGP_GraphGetArcByID(const RGP_EditorScene_t* scene, RGP_GraphArcID_t id);
RGP_GraphPoint_t* RGP_GraphGetPointByPosition(const RGP_EditorScene_t* scene, const ILDA_vector3f pos, float precision);
RGP_GraphPlayerData_t* RGP_GraphPlayerQueryDataByID(const RGP_EditorScene_t* scene, RGP_AppWorkerID id);
int32_t RGP_GraphPlayerQueryItByID(const RGP_EditorScene_t* scene, RGP_AppWorkerID id);

RGP_GraphPointMark_t* RGP_GraphGenerateMarksList(const RGP_EditorScene_t* scene);
void RGP_GraphClearMarksList(RGP_GraphPointMark_t* marks);
Bool RGP_GraphPointIsMarked(RGP_GraphPointMark_t* marks, RGP_GraphPointID_t id);
void RGP_GraphPointMarkPoint(RGP_GraphPointMark_t* marks, RGP_GraphPointID_t id);

float RGP_GraphGetAppDeltaTime(RGP_EditorScene_t* scene);

void RGP_GraphGenerate(RGP_EditorScene_t* scene, uint32_t pointAmount, const ILDA_vector3f* arcColor, const ILDA_vector3f* pointColor, Bool canHaveCircuit, Bool isWeigthed, float arcProb);
void RGP_GraphDestroy(RGP_EditorScene_t* scene);
