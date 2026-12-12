#pragma once
#include "Editor/GraphData.h"

typedef struct RGP_GraphParkourData_s RGP_GraphParkourData_t;

void RGP_GraphParkourInit(const RGP_EditorScene_t* scene, RGP_GraphParkourData_t* data, const ILDA_vector3f* markedColor);
void RGP_GraphParkourShutdown(const RGP_EditorScene_t* scene, RGP_GraphParkourData_t* data);

//if id is < 0 then only return currentIt pointe id, otherwise set the currentId point id and return it
RGP_GraphPointID_t RGP_GraphParkourCurrentIt(RGP_GraphParkourData_t* data, RGP_GraphPointID_t id);

void RGP_GraphParkourMarkPoint(const RGP_EditorScene_t* scene, RGP_GraphParkourData_t* data, RGP_GraphPointID_t pointA, RGP_GraphPointID_t pointB);
