#pragma once
#include "Editor/GraphParkour.h"

typedef struct RGP_GraphBellmanFordData_s RGP_GraphBellmanFordData_t;

//will auto stop at the end of the parkour
void RGP_GraphParkourStartBellmanFord(RGP_EditorScene_t* scene,
        const ILDA_vector3f* defaultArcColor, const ILDA_vector3f* markedArcColor, const ILDA_vector3f* defaultPointColor, const ILDA_vector3f* currentItPointColor,
        RGP_GraphParkourOnEnd onEndCallback, float updateDelay);
void RGP_GraphParkourStopBellmanFord(RGP_GraphParkourData_t* data);

RGP_GraphParkourData_t* RGP_GraphParkourBellmanFordCreateData(RGP_EditorScene_t* scene,
        const ILDA_vector3f* defaultArcColor, const ILDA_vector3f* markedArcColor, const ILDA_vector3f* defaultPointColor, const ILDA_vector3f* currentItPointColor,
        RGP_GraphParkourOnEnd onEndCallback, float updateDelay);
void RGP_GraphParkourBellmanFordDestroyData(RGP_GraphParkourData_t* data);

void RGP_GraphParkourBellmanFordInit(RGP_GraphParkourData_t* data);
void RGP_GraphParkourBellmanFordUpdate(RGP_GraphParkourData_t* data);
void RGP_GraphParkourBellmanFordShutdown(RGP_GraphParkourData_t* data);

