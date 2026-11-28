#pragma once
#include "Application.h"

typedef struct RGP_GraphArc_s RGP_GraphArc_t;
typedef struct RGP_GraphPoint_s RGP_GraphPoint_t;
#define RGP_GRAP_HOINT_VALUE_SIZE 4
typedef size_t RGP_GraphListID_t;

struct RGP_GraphPoint_s
{
    RGP_GraphListID_t id;
    ILDA_vector3f position;
    ILDA_vector3f color;
    RGP_GraphListID_t* nexts;
    uint32_t nextCount;
    char value[RGP_GRAP_HOINT_VALUE_SIZE];
};

struct RGP_GraphArc_s
{
    RGP_GraphListID_t start;
    RGP_GraphListID_t end;
    int32_t value;
    ILDA_vector3f color;
    Bool isDirected;
    Bool isWeigthed;
};

typedef struct RGP_EditorScene_t
{
    RGP_Application_t* app;
    RGP_GraphPoint_t* graphPoints;
    RGP_GraphArc_t* arcs;
    size_t pointCount;
    size_t arcCount;

    RGP_2DCamera_t cam;
    size_t drawCallStatAmount;
    Bool isRunning;
    const char padding[7];
} RGP_EditorScene_t;

void RGP_GraphGeneratorProcess(RGP_EditorScene_t* scene);

RGP_GraphPoint_t* RGP_GraphGetPointByID(RGP_EditorScene_t* scene, RGP_GraphListID_t id);
RGP_GraphArc_t* RGP_GraphGetArcByID(RGP_EditorScene_t* scene, RGP_GraphListID_t id);

void RGP_GraphGenerate(RGP_EditorScene_t* scene, uint32_t pointAmount, Bool canHaveCircuit, Bool isWeigthed);
void RGP_GraphDestroy(RGP_EditorScene_t* scene);
