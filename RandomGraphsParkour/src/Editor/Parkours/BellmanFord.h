#pragma once
#include "Editor/GraphParkour.h"

typedef struct RGP_GraphBellmanFordData_s RGP_GraphBellmanFordData_t;

//will auto stop at the end of the parkour
void RGP_GraphParkourStartBellmanFord(RGP_EditorScene_t* scene, RGP_GraphParkourInfo_t* info);
void RGP_GraphParkourStopBellmanFord(RGP_GraphParkourData_t* data);

RGP_GraphParkourData_t* RGP_GraphParkourBellmanFordCreateData(RGP_EditorScene_t* scene, RGP_GraphParkourInfo_t* info);
void RGP_GraphParkourBellmanFordDestroyData(RGP_GraphParkourData_t* data);

void RGP_GraphParkourBellmanFordInit(RGP_GraphParkourData_t* data);
void RGP_GraphParkourBellmanFordUpdate(RGP_GraphParkourData_t* data);
void RGP_GraphParkourBellmanFordShutdown(RGP_GraphParkourData_t* data);

