#include "Editor/Nuklear/EditorGUI.h"
#include "Editor/Nuklear/EditorGUIFields.h"
#include "Editor/GraphData.h"
#include "Editor/Parkours/BellmanFord.h"
#include "Event/Event.h"
#include "GLFW/glfw3.h"
#include "Renderer/Camera.h"
#include <nuklear.h>

#include "Editor/Parkours/BasicDFS.h"
#include "Editor/Parkours/BasicBFS.h"

static void RGP_GraphOnDfsParkourEnd(RGP_GraphDfsData_t* data)
{
    RGP_LOG_DEBUG("DFS parkour has ended");
}

void RGP_EditorUpdateGUI(RGP_EditorScene_t* scene)
{
    RGP_Application_t* app = scene->app;
    RGP_Window_t* ctxWindow = &app->window;
    struct nk_context* ctx = ctxWindow->guiContext;

    //default example window
    enum {RED, GREEN};
    static int op = RED;
    static float value = 0.f;
    static float value2 = 0.f;

    struct nk_style* s = &ctx->style;
    RGP_EditorGUIFieldPushDefaultStyle(ctx);
    if (nk_begin(ctx, "Editor", nk_rect(s->window.border / 2.f, s->window.border / 2.f, 250, ctxWindow->height - s->window.border),
                NK_WINDOW_BORDER | NK_WINDOW_TITLE))
    {
        /* fixed widget pixel width */
        nk_spacer(ctx);

        RGP_EditorGUIFieldSlider(ctx, "Arc prob : ", 110, 0.1f, &scene->arcProb, 1.0f, 0.1f);

        nk_layout_row_static(ctx, 30, 120, 1);
        if (nk_button_label(ctx, "Generate graph"))
        {
            RGP_ApplicationTask_t task =
            {
                .data = scene,
                .callback = (RGP_RoutineFunc_t)RGP_GraphProcessGeneration,
                .needsThread = 1,
            };
            RGP_AppAddTask(scene->app, &task);
        }

        if(scene->graphPoints != NULL)
        {
            RGP_EditorGUIFieldColorInput(ctx, "#marked color", &scene->markedArcColor, 320);

            if (nk_button_label(ctx, "DFS parkour"))
            {
                ILDA_vector3f currentItPointColor = {.x = 0.1f, .y = 1.f, .z = 1.0f };
                RGP_GraphParkourStartDfs(scene, &scene->arcs[0].color, &scene->markedArcColor, &scene->graphPoints[0].color, &currentItPointColor, NULL, 1.f);
            }

            if (nk_button_label(ctx, "BFS parkour"))
            {
                ILDA_vector3f currentItPointColor = {.x = 0.1f, .y = 1.f, .z = 1.0f };
                RGP_GraphParkourStartBfs(scene, &scene->arcs[0].color, &scene->markedArcColor, &scene->graphPoints[0].color, &currentItPointColor, NULL, 1.f);
            }

            if (nk_button_label(ctx, "Bellman-Ford parkour"))
            {
                ILDA_vector3f currentItPointColor = {.x = 0.1f, .y = 1.f, .z = 1.0f };
                RGP_GraphParkourStartBellmanFord(scene, &scene->arcs[0].color, &scene->markedArcColor, &scene->graphPoints[0].color, &currentItPointColor, NULL, 1.f);
            }

            if(scene->currentParkours != NULL)
            {
                int32_t count = RGP_ListGetCount(scene->currentParkours);
                if(count > 0)
                {
                    const static float slowestUpdateDelay = 2.0f;
                    float speed = slowestUpdateDelay - scene->currentParkours[0].defaults.updateDelay;
                    RGP_EditorGUIFieldSlider(ctx, "#Parkour Speed : ", 110, 0.0f, &speed, 2.0f, 0.1f);
                    for(int32_t i = 0; i < count; ++i)
                    {
                        scene->currentParkours[i].defaults.updateDelay = slowestUpdateDelay - speed;
                    }
                }
            }

            nk_layout_row_static(ctx, 30, 120, 1);
            nk_layout_row_static(ctx, 30, 120, 1);
            if (nk_button_label(ctx, "Reset parkour"))
            {
                RGP_GraphResetColor(scene);
            }

            if (nk_button_label(ctx, "Destroy graph"))
            {
                RGP_ApplicationTask_t task =
                {
                    .data = scene,
                    .callback = (RGP_RoutineFunc_t)RGP_GraphProcessDestruction,
                    .needsThread = 1,
                };
                RGP_AppAddTask(scene->app, &task);
            }
        }

        //Cam controller
        ILDA_vector3f NewPos = scene->cam.position;
        RGP_EditorGUIFieldVec2Input(ctx, "#Cam X :", "#Cam Y :", 200, -FLT_MAX, &NewPos.x, &NewPos.y, FLT_MAX);
        nk_layout_row_end(ctx);

        if(NewPos.x != scene->cam.position.x || NewPos.y != scene->cam.position.y)
        {
            RGP_CameraUpdatePosition(&scene->cam, &NewPos);
        }

        nk_layout_row_begin(ctx, NK_STATIC, 30, 2);
        {
            char zoomLevel[512];
            RGP_StringFormat(zoomLevel, 512, "Zoom : %f", scene->cam.zoom);
            nk_layout_row_push(ctx, 110);
            nk_label(ctx, zoomLevel, NK_TEXT_LEFT);
        }
        nk_layout_row_end(ctx);

        //Stats
        nk_layout_row_begin(ctx, NK_STATIC, 30, 2);
        {
            char drawCallAmount[512];
            RGP_StringFormat(drawCallAmount, 512, "draw call : %lld", scene->drawCallStatAmount);
            nk_layout_row_push(ctx, 110);
            nk_label(ctx, drawCallAmount, NK_TEXT_LEFT);
        }
        nk_layout_row_end(ctx);
    }
    nk_end(ctx);
    RGP_EditorGUIFieldPopDefaultStyle(ctx);
    //----
}

Bool RGP_EditorGUIEvent(RGP_EditorScene_t* scene, RPG_WindowEventType type, void* eventData)
{
    if(type == RPG_WINDOW_EVENT_TYPE_SCROLL)
    {
        RGP_WindowEventScroll_t* data = eventData;
        RGP_CameraZoom(&scene->cam, ILDA_clamp(scene->cam.zoom - data->yoffset, 0.2f, 10.f));

        return 1;
    }
    else if(type == RPG_WINDOW_EVENT_TYPE_CURSOR_POS)
    {
        RGP_WindowEventCursorPos_t* data = eventData;
        if(scene->mouseBtn[0])
        {
            ILDA_vector2d delta = {.x = data->x, .y = data->y};
            ILDA_vector2d_sub(&delta, &scene->lastMouseDelta);
            ILDA_vector3f camPos = scene->cam.position;
            camPos.x -= delta.x / 200.f * scene->cam.zoom;
            camPos.y += delta.y / 200.f * scene->cam.zoom;
            RGP_CameraUpdatePosition(&scene->cam, &camPos);
        }
        scene->lastMouseDelta.x = data->x;
        scene->lastMouseDelta.y = data->y;
    }

    else if(type == RPG_WINDOW_EVENT_TYPE_MOUSE)
    {
        RGP_WindowEventMouse_t* data = eventData;
        if(data->button == GLFW_MOUSE_BUTTON_1)
        {
            scene->mouseBtn[0] = data->action == GLFW_PRESS;
        }
        if(data->button == GLFW_MOUSE_BUTTON_2)
        {
            scene->mouseBtn[1] = data->action == GLFW_PRESS;
        }

        return 1;
    }

    return 0;
}
