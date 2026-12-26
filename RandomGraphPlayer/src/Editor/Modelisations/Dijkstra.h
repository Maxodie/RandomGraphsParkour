#pragma once
#include "Editor/GraphPlayer.h"

typedef struct RGP_GraphDijkstraData_s RGP_GraphDijkstraData_t;

//will auto stop at the end of the parkour
void RGP_GraphPlayerStartDijkstra(RGP_EditorScene_t* scene, RGP_GraphPlayerInfo_t* info);
void RGP_GraphPlayerStopDijkstra(RGP_GraphPlayerData_t* data);

RGP_GraphPlayerData_t* RGP_GraphPlayerDijkstraCreateData(RGP_EditorScene_t* scene, RGP_GraphPlayerInfo_t* info);
void RGP_GraphPlayerDijkstraDestroyData(RGP_GraphPlayerData_t* data);

void RGP_GraphPlayerDijkstraInit(RGP_GraphPlayerData_t* data);
void RGP_GraphPlayerDijkstraUpdate(RGP_GraphPlayerData_t* data);
void RGP_GraphPlayerDijkstraShutdown(RGP_GraphPlayerData_t* data);
