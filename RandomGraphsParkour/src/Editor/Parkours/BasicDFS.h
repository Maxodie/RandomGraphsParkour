#pragma once
#include "Editor/GraphParkour.h"

typedef struct RGP_GraphDfsData_s RGP_GraphDfsData_t;

//will auto stop at the end of the parkour
void RGP_GraphParkourStartDfs(RGP_EditorScene_t* scene, const ILDA_vector3f* markedColor, RGP_GraphParkourOnEnd onEndCallback, float updateDelay);
void RGP_GraphParkourStopDfs(RGP_EditorScene_t* scene);

RGP_GraphDfsData_t* RGP_GraphParkourDfsCreateData(RGP_EditorScene_t* scene, const ILDA_vector3f* markedColor, RGP_GraphParkourOnEnd onEndCallback, float updateDelay);
void RGP_GraphParkourDfsDestroyData(RGP_GraphDfsData_t* data);

void RGP_GraphParkourDfsInit(RGP_GraphDfsData_t* data);
void RGP_GraphParkourDfsUpdate(RGP_GraphDfsData_t* data);
void RGP_GraphParkourDfsShutdown(RGP_GraphDfsData_t* data);
