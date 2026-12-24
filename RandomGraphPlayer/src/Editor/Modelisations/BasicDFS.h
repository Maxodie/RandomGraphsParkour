#pragma once
#include "Editor/GraphPlayer.h"

typedef struct RGP_GraphDfsData_s RGP_GraphDfsData_t;

//will auto stop at the end of the parkour
void RGP_GraphPlayerStartDfs(RGP_EditorScene_t* scene, RGP_GraphPlayerInfo_t* info);
void RGP_GraphPlayerStopDfs(RGP_GraphPlayerData_t* data);

RGP_GraphPlayerData_t* RGP_GraphPlayerDfsCreateData(RGP_EditorScene_t* scene, RGP_GraphPlayerInfo_t* info);
void RGP_GraphPlayerDfsDestroyData(RGP_GraphPlayerData_t* data);

void RGP_GraphPlayerDfsInit(RGP_GraphPlayerData_t* data);
void RGP_GraphPlayerDfsUpdate(RGP_GraphPlayerData_t* data);
void RGP_GraphPlayerDfsShutdown(RGP_GraphPlayerData_t* data);
