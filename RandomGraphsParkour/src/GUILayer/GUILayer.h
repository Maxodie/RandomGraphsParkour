#pragma once
#include "Core.h"
#include "Event/Event.h"

void RGP_GuiInit(RGP_Window_t* ctxWindow);
void RGP_GuiShutdown();

Bool RGP_GUIHandleEvent(RGP_Window_t* ctxWindow, RPG_WindowEventType eventType, void* eventData);

void RGP_GuiBegin();
void RGP_GuiEnd(RGP_Window_t* ctxWindow);
