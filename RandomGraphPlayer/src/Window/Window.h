#pragma once
#include "Core.h"
#include "Event/Event.h"

struct RGP_Window_s
{
    void* native;
    int32_t width, height;
    const char* name;
    RGP_Application_t* ctx;
    RGP_WindowAppEventCallback_t EventCallback;
    struct nk_context* guiContext;
};

Bool RGP_WindowInitializeAPI();

Bool RGP_WindowCreate(
        RGP_Window_t* outWindow, RGP_Application_t* application,
        int32_t width, int32_t height, const char* name,
        RGP_WindowAppEventCallback_t
        );
void RGP_WindowDestroy(RGP_Window_t* outWindow);

void RGP_WindowPoll();
void RGP_WindowSwapBuffers(RGP_Window_t* window);

void RGP_WindowGetMousePos(RGP_Window_t* window, ILDA_vector2d* outPos);
