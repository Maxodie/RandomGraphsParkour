#pragma once
#include "Editor/GraphParkour.h"

typedef struct RGP_GraphBfsData_s RGP_GraphBfsData_t;

//will auto stop at the end of the parkour
void RGP_GraphParkourStartBfs(RGP_EditorScene_t* scene, const ILDA_vector3f* markedColor, RGP_GraphParkourOnEnd onEndCallback, float updateDelay);
void RGP_GraphParkourStopBfs(RGP_EditorScene_t* scene);

RGP_GraphBfsData_t* RGP_GraphParkourBfsCreateData(RGP_EditorScene_t* scene, const ILDA_vector3f* markedColor, RGP_GraphParkourOnEnd onEndCallback, float updateDelay);
void RGP_GraphParkourBfsDestroyData(RGP_GraphBfsData_t* data);

void RGP_GraphParkourBfsInit(RGP_GraphBfsData_t* data);
void RGP_GraphParkourBfsUpdate(RGP_GraphBfsData_t* data);
void RGP_GraphParkourBfsShutdown(RGP_GraphBfsData_t* data);
