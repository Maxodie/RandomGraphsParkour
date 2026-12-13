#pragma once
#include "Core.h"
#include "Editor/GraphData.h"

void RGP_EditorInit(RGP_EditorScene_t* scene);
void RGP_EditorShutdown(RGP_EditorScene_t* scene);

Bool RGP_EditorEvent(RGP_EditorScene_t* scene, RPG_WindowEventType type, void* eventData);

void RGP_EditorUpdate(RGP_EditorScene_t* scene);
