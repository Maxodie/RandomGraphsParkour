#pragma once
#include "Editor/GraphParkour.h"

typedef struct RGP_GraphDijkstraData_s RGP_GraphDijkstraData_t;

//will auto stop at the end of the parkour
void RGP_GraphParkourStartDijkstra(RGP_EditorScene_t* scene, RGP_GraphParkourInfo_t* info);
void RGP_GraphParkourStopDijkstra(RGP_GraphParkourData_t* data);

RGP_GraphParkourData_t* RGP_GraphParkourDijkstraCreateData(RGP_EditorScene_t* scene, RGP_GraphParkourInfo_t* info);
void RGP_GraphParkourDijkstraDestroyData(RGP_GraphParkourData_t* data);

void RGP_GraphParkourDijkstraInit(RGP_GraphParkourData_t* data);
void RGP_GraphParkourDijkstraUpdate(RGP_GraphParkourData_t* data);
void RGP_GraphParkourDijkstraShutdown(RGP_GraphParkourData_t* data);

