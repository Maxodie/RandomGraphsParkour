#pragma once
#include "Editor/GraphPlayer.h"

typedef struct RGP_GraphBfsData_s RGP_GraphBfsData_t;

//will auto stop at the end of the parkour
void RGP_GraphPlayerStartBfs(RGP_EditorScene_t* scene, RGP_GraphPlayerInfo_t* info);
void RGP_GraphPlayerStopBfs(RGP_GraphPlayerData_t* data);

RGP_GraphPlayerData_t* RGP_GraphPlayerBfsCreateData(RGP_EditorScene_t* scene, RGP_GraphPlayerInfo_t* info);
void RGP_GraphPlayerBfsDestroyData(RGP_GraphPlayerData_t* data);

void RGP_GraphPlayerBfsInit(RGP_GraphPlayerData_t* data);
void RGP_GraphPlayerBfsUpdate(RGP_GraphPlayerData_t* data);
void RGP_GraphPlayerBfsShutdown(RGP_GraphPlayerData_t* data);
