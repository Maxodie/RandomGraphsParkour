#pragma once
#include "Editor/GraphData.h"

typedef struct RGP_GraphParkourData_s RGP_GraphParkourData_t;
typedef void (*RGP_GraphParkourOnEnd)(void* data);

typedef struct RGP_GraphParkourDefaults_s
{
    RGP_GraphParkourOnEnd onEndCallback;
    float timer;
    float updateDelay;
} RGP_GraphParkourDefaults_t;

RGP_GraphParkourData_t* RGP_GraphParkourCreate();
void RGP_GraphParkourDestroy(RGP_GraphParkourData_t* data);

void RGP_GraphParkourInit(const RGP_EditorScene_t* scene, RGP_GraphParkourData_t* data, const ILDA_vector3f* markedColor);
void RGP_GraphParkourShutdown(const RGP_EditorScene_t* scene, RGP_GraphParkourData_t* data);

//if id is < 0 then only return currentIt point id, otherwise set the currentId point id and return it
RGP_GraphPointID_t RGP_GraphParkourCurrentIt(RGP_GraphParkourData_t* data, RGP_GraphPointID_t id);
RGP_GraphPointMark_t* RGP_GraphParkourGetMarks(RGP_GraphParkourData_t* data);

void RGP_GraphParkourMarkPoint(const RGP_EditorScene_t* scene, RGP_GraphParkourData_t* data, RGP_GraphPointID_t pointA, RGP_GraphPointID_t pointB);
