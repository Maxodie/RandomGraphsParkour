#pragma once
#include "Editor/GraphParkour.h"

typedef struct RGP_GraphBfsData_s RGP_GraphBfsData_t;

//will auto stop at the end of the parkour
void RGP_GraphParkourStartBfs(RGP_EditorScene_t* scene,
        const ILDA_vector3f* defaultArcColor, const ILDA_vector3f* markedArcColor, const ILDA_vector3f* defaultPointColor, const ILDA_vector3f* currentItPointColor,
        RGP_GraphParkourOnEnd onEndCallback, float updateDelay);
void RGP_GraphParkourStopBfs(RGP_GraphParkourData_t* data);

RGP_GraphParkourData_t* RGP_GraphParkourBfsCreateData(RGP_EditorScene_t* scene,
        const ILDA_vector3f* defaultArcColor, const ILDA_vector3f* markedArcColor, const ILDA_vector3f* defaultPointColor, const ILDA_vector3f* currentItPointColor,
        RGP_GraphParkourOnEnd onEndCallback, float updateDelay);
void RGP_GraphParkourBfsDestroyData(RGP_GraphParkourData_t* data);

void RGP_GraphParkourBfsInit(RGP_GraphParkourData_t* data);
void RGP_GraphParkourBfsUpdate(RGP_GraphParkourData_t* data);
void RGP_GraphParkourBfsShutdown(RGP_GraphParkourData_t* data);
