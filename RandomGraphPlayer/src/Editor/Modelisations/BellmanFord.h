#pragma once
#include "Editor/GraphPlayer.h"

typedef struct RGP_GraphBellmanFordData_s RGP_GraphBellmanFordData_t;

//will auto stop at the end of the parkour
void RGP_GraphPlayerStartBellmanFord(RGP_EditorScene_t* scene, RGP_GraphPlayerInfo_t* info);
void RGP_GraphPlayerStopBellmanFord(RGP_GraphPlayerData_t* data);

RGP_GraphPlayerData_t* RGP_GraphPlayerBellmanFordCreateData(RGP_EditorScene_t* scene, RGP_GraphPlayerInfo_t* info);
void RGP_GraphPlayerBellmanFordDestroyData(RGP_GraphPlayerData_t* data);

void RGP_GraphPlayerBellmanFordInit(RGP_GraphPlayerData_t* data);
void RGP_GraphPlayerBellmanFordUpdate(RGP_GraphPlayerData_t* data);
void RGP_GraphPlayerBellmanFordShutdown(RGP_GraphPlayerData_t* data);

