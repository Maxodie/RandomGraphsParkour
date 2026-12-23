#pragma once
#include "Editor/GraphLoop.h"

void RGP_EditorUpdateGUI(RGP_EditorScene_t* scene);

Bool RGP_EditorGUIEvent(RGP_EditorScene_t* scene, RPG_WindowEventType type, void* eventData);
void RGP_EditorGUIShutdown(RGP_EditorScene_t* scene);
