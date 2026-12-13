#include "Editor/EditorGUI.h"
#include "Editor/GraphData.h"
#include "Event/Event.h"
#include "GLFW/glfw3.h"
#include "Renderer/Camera.h"
#include <nuklear.h>

void RGP_EditorUpdateGUI(RGP_EditorScene_t* scene)
{
    RGP_Application_t* app = scene->app;
    RGP_Window_t* ctxWindow = &app->window;

    //default example window
    enum {RED, GREEN};
    static int op = RED;
    static float value = 0.f;
    static float value2 = 0.f;
    if (nk_begin(ctxWindow->guiContext, "Show", nk_rect(50, 50, 250, 470),
                NK_WINDOW_BORDER|NK_WINDOW_MOVABLE|NK_WINDOW_CLOSABLE))
    {
        /* fixed widget pixel width */
        nk_layout_row_static(ctxWindow->guiContext, 30, 120, 1);
        if (nk_button_label(ctxWindow->guiContext, "Generate graph"))
        {
            RGP_ApplicationTask_t task =
            {
                .data = scene,
                .callback = (RGP_RoutineFunc_t)RGP_GraphGeneratorProcess,
                .needsThread = 1,
            };
            RGP_AppAddTask(scene->app, &task);
        }

        if(scene->graphPoints != NULL)
        {
            if (nk_button_label(ctxWindow->guiContext, "parkour graph"))
            {
                // RGP_ApplicationWorkerInfo_t task =
                // {
                //     .data = scene,
                //     .initCallback = NULL,
                //     .updateCallback = (RGP_RoutineFunc_t)ParkourTest,
                //     .shutdownCallback = NULL,
                //     .needsThread = 1,
                // };
                // workerID = RGP_AppAddWorker(scene->app, &task);
            }

            nk_layout_row_static(ctxWindow->guiContext, 30, 120, 1);
            nk_layout_row_static(ctxWindow->guiContext, 30, 120, 1);
            if (nk_button_label(ctxWindow->guiContext, "Clear graph"))
            {
                RGP_ApplicationTask_t task =
                {
                    .data = scene,
                    .callback = (RGP_RoutineFunc_t)RGP_GraphDestroy,
                    .needsThread = 1,
                };
                RGP_AppAddTask(scene->app, &task);
            }
        }
        /* fixed widget window ratio width */
        nk_layout_row_dynamic(ctxWindow->guiContext, 30, 2);
        if (nk_option_label(ctxWindow->guiContext, "Red", op == RED)) op = RED;
        if (nk_option_label(ctxWindow->guiContext, "Green", op == GREEN)) op = GREEN;

        /* custom widget pixel width */
        nk_layout_row_begin(ctxWindow->guiContext, NK_STATIC, 30, 2);
        {
            nk_layout_row_push(ctxWindow->guiContext, 110);
            nk_label(ctxWindow->guiContext, "Point vertical : ", NK_TEXT_LEFT);
            nk_slider_float(ctxWindow->guiContext, -1.0f, &value, 1.0f, 0.1f);
        }
        nk_layout_row_end(ctxWindow->guiContext);

        //custom x pos
        nk_layout_row_begin(ctxWindow->guiContext, NK_STATIC, 30, 2);
        {
            nk_layout_row_push(ctxWindow->guiContext, 110);
            nk_label(ctxWindow->guiContext, "Point horizontal : ", NK_TEXT_LEFT);
            nk_slider_float(ctxWindow->guiContext, -1.0f, &value2, 1.0f, 0.1f);
        }
        nk_layout_row_end(ctxWindow->guiContext);

        //Cam controller
        ILDA_vector3f NewPos = scene->cam.position;
        nk_layout_row_begin(ctxWindow->guiContext, NK_STATIC, 30, 2);
        {
            nk_layout_row_push(ctxWindow->guiContext, 110);
            nk_label(ctxWindow->guiContext, "Cam X : ", NK_TEXT_LEFT);
            nk_property_float(ctxWindow->guiContext, "#Xcam", -FLT_MAX, &NewPos.x, FLT_MAX, 0.1f, 0.1f);
        }
        nk_layout_row_end(ctxWindow->guiContext);
        nk_layout_row_begin(ctxWindow->guiContext, NK_STATIC, 30, 2);
        {
            nk_layout_row_push(ctxWindow->guiContext, 110);
            nk_label(ctxWindow->guiContext, "Cam Y : ", NK_TEXT_LEFT);
            nk_property_float(ctxWindow->guiContext, "#Ycam", -FLT_MAX, &NewPos.y, FLT_MAX, 0.1f, 0.1f);
        }
        nk_layout_row_end(ctxWindow->guiContext);

        if(NewPos.x != scene->cam.position.x || NewPos.y != scene->cam.position.y)
        {
            RGP_CameraUpdatePosition(&scene->cam, &NewPos);
        }

        nk_layout_row_begin(ctxWindow->guiContext, NK_STATIC, 30, 2);
        {
            char zoomLevel[512];
            RGP_StringFormat(zoomLevel, 512, "Zoom : %f", scene->cam.zoom);
            nk_layout_row_push(ctxWindow->guiContext, 110);
            nk_label(ctxWindow->guiContext, zoomLevel, NK_TEXT_LEFT);
        }
        nk_layout_row_end(ctxWindow->guiContext);

        //Stats
        nk_layout_row_begin(ctxWindow->guiContext, NK_STATIC, 30, 2);
        {
            char drawCallAmount[512];
            RGP_StringFormat(drawCallAmount, 512, "draw call : %lld", scene->drawCallStatAmount);
            nk_layout_row_push(ctxWindow->guiContext, 110);
            nk_label(ctxWindow->guiContext, drawCallAmount, NK_TEXT_LEFT);
        }
        nk_layout_row_end(ctxWindow->guiContext);
    }
    nk_end(ctxWindow->guiContext);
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
