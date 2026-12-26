#include "Editor/Nuklear/EditorGUI.h"
#include "Editor/Nuklear/EditorGUIFields.h"
#include "Editor/GraphData.h"
#include "Event/Event.h"
#include "GLFW/glfw3.h"
#include "Renderer/Camera.h"
#include <nuklear.h>

#include "Editor/Modelisations/BasicDFS.h"
#include "Editor/Modelisations/BasicBFS.h"
#include "Editor/Modelisations/BellmanFord.h"
#include "Editor/Modelisations/Dijkstra.h"

RGP_EditorFieldAnimPanel_t playerInfoAnimMenu;

static void RGP_EditorGUIInitPlayerInfo(RGP_EditorScene_t* scene, RGP_GraphPlayerInfo_t* outInfo, char name[RGP_GRAPH_PLAYER_INFO_LEN])
{
    outInfo->scene = scene;
    outInfo->defaultArcColor = &scene->defaultArcColor;
    outInfo->markedArcColor = &scene->markedArcColor;
    outInfo->defaultPointColor = &scene->defaultPointColor;
    outInfo->currentItPointColor = &scene->currentPointItColor;
    outInfo->onEndCallback = NULL;
    outInfo->updateDelay = scene->playerUpdateDelay;
    strcpy(outInfo->name, name);
}

void RGP_EditorUpdateGUI(RGP_EditorScene_t* scene)
{
    RGP_Application_t* app = scene->app;
    RGP_Window_t* ctxWindow = &app->window;
    struct nk_context* ctx = ctxWindow->guiContext;

    //default example window
    const static float defaultWidth = 220.f;
    const static float menuWidth = 250.f;

    RGP_EditorFieldCenteredRow_t rowField;
    RGP_EditorFieldCenteredRow_t mainRowField;
    struct nk_style* s = &ctx->style;
    RGP_EditorGUIFieldPushDefaultStyle(ctx);
    if (nk_begin(ctx, "Editor", nk_rect(s->window.border / 2.f, s->window.border / 2.f, menuWidth, ctxWindow->height - s->window.border),
                NK_WINDOW_BORDER | NK_WINDOW_TITLE | NK_WINDOW_NO_SCROLLBAR))
    {
        /* fixed widget pixel width */

        RGP_EditorGUIFieldRowCenteredStart(ctx, &mainRowField, 1, 150, 5);
        RGP_EditorGUIFieldRowCenteredPushWidget(ctx, &mainRowField);
        if(nk_group_begin(ctx, "Generate Graph", NK_WINDOW_TITLE | NK_WINDOW_NO_SCROLLBAR))
        {
            RGP_EditorGUIFieldSlider(ctx, "Arc Prob : ", 110, 0.1f, &scene->arcProb, 1.0f, 0.1f);

            RGP_EditorGUIFieldRowCenteredStart(ctx, &rowField, 1, 30, 36);

            RGP_EditorGUIFieldRowCenteredPushWidget(ctx, &rowField);
            if (nk_button_label(ctx, "Generate Graph"))
            {
                RGP_ApplicationTask_t task =
                {
                    .data = scene,
                    .callback = (RGP_RoutineFunc_t)RGP_GraphProcessGeneration,
                    .needsThread = 1,
                };
                RGP_AppAddTask(scene->app, &task);
            }

            RGP_EditorGUIFieldRowEnd(ctx);

            if(scene->graphPoints == NULL)
            {
                nk_widget_disable_begin(ctx);
            }

            RGP_EditorGUIFieldRowCenteredStart(ctx, &rowField, 2, 30, 10);
            RGP_EditorGUIFieldRowCenteredPushWidget(ctx, &rowField);

            if (nk_button_label(ctx, "Reset"))
            {
                RGP_GraphResetPlayers(scene);
            }

            RGP_EditorGUIFieldRowCenteredPushWidget(ctx, &rowField);
            if (nk_button_label(ctx, "Destroy"))
            {
                RGP_ApplicationTask_t task =
                {
                    .data = scene,
                    .callback = (RGP_RoutineFunc_t)RGP_GraphProcessDestruction,
                    .needsThread = 1,
                };
                RGP_AppAddTask(scene->app, &task);
            }

            RGP_EditorGUIFieldRowEnd(ctx);

            nk_group_end(ctx);
        }
        RGP_EditorGUIFieldRowEnd(ctx);

        RGP_EditorGUIFieldRowCenteredStart(ctx, &mainRowField, 1, 150, 5);
        RGP_EditorGUIFieldRowCenteredPushWidget(ctx, &mainRowField);
        if(nk_group_begin(ctx, "Player Params", NK_WINDOW_TITLE | NK_WINDOW_NO_SCROLLBAR))
        {
            RGP_EditorGUIFieldColorInput(ctx, "Arc Color :", &scene->markedArcColor, defaultWidth);
            RGP_EditorGUIFieldColorInput(ctx, "Point Color :", &scene->currentPointItColor, defaultWidth);

            const static float slowestUpdateDelay = 2.0f;
            float speed = slowestUpdateDelay - scene->playerUpdateDelay;
            RGP_EditorGUIFieldSlider(ctx, "Speed : ", 110, 0.1f, &speed, 2.0f, 0.1f);
            scene->playerUpdateDelay = slowestUpdateDelay - speed;

            int32_t count = RGP_ListGetCount(scene->currentPlayers);
            for(int32_t i = 0; i < count; ++i)
            {
                scene->currentPlayers[i]->defaults.updateDelay = scene->playerUpdateDelay;
            }

            nk_group_end(ctx);
        }
        RGP_EditorGUIFieldRowEnd(ctx);

        RGP_EditorGUIFieldRowCenteredStart(ctx, &mainRowField, 1, 150, 5);
        RGP_EditorGUIFieldRowCenteredPushWidget(ctx, &mainRowField);
        if(nk_group_begin(ctx, "Player Algorithms", NK_WINDOW_TITLE | NK_WINDOW_NO_SCROLLBAR))
        {
            RGP_EditorGUIFieldRowCenteredStart(ctx, &rowField, 2, 30, 10);
            RGP_EditorGUIFieldRowCenteredPushWidget(ctx, &rowField);
            if (nk_button_label(ctx, "DFS"))
            {
                RGP_GraphPlayerInfo_t info;
                RGP_EditorGUIInitPlayerInfo(scene, &info, "DFS");
                RGP_GraphPlayerStartDfs(scene, &info);
            }

            RGP_EditorGUIFieldRowCenteredPushWidget(ctx, &rowField);
            if (nk_button_label(ctx, "BFS"))
            {
                RGP_GraphPlayerInfo_t info;
                RGP_EditorGUIInitPlayerInfo(scene, &info, "BFS");
                RGP_GraphPlayerStartBfs(scene, &info);
            }

            RGP_EditorGUIFieldRowCenteredPushWidget(ctx, &rowField);
            if (nk_button_label(ctx, "Bellman-Ford"))
            {
                RGP_GraphPlayerInfo_t info;
                RGP_EditorGUIInitPlayerInfo(scene, &info, "BF");
                RGP_GraphPlayerStartBellmanFord(scene, &info);
            }

            RGP_EditorGUIFieldRowCenteredPushWidget(ctx, &rowField);
            if (nk_button_label(ctx, "Dijkstra"))
            {
                RGP_GraphPlayerInfo_t info;
                RGP_EditorGUIInitPlayerInfo(scene, &info, "Dijk");
                RGP_GraphPlayerStartDijkstra(scene, &info);
            }

            if(scene->graphPoints == NULL)
            {
                nk_widget_disable_end(ctx);
            }

            RGP_EditorGUIFieldRowEnd(ctx);

            nk_group_end(ctx);
        }
        RGP_EditorGUIFieldRowEnd(ctx);

        RGP_EditorGUIFieldRowCenteredStart(ctx, &mainRowField, 1, 180, 5);
        RGP_EditorGUIFieldRowCenteredPushWidget(ctx, &mainRowField);
        if(nk_group_begin(ctx, "Additionals Info", NK_WINDOW_TITLE | NK_WINDOW_NO_SCROLLBAR))
        {
            ILDA_vector3f NewPos = scene->cam.position;
            RGP_EditorGUIFieldSubtitle(ctx, "Camera Position :", NK_TEXT_LEFT);
            RGP_EditorGUIFieldVec2Input(ctx, "#X:", "#Y :", 200, -FLT_MAX, &NewPos.x, &NewPos.y, FLT_MAX);

            if(NewPos.x != scene->cam.position.x || NewPos.y != scene->cam.position.y)
            {
                RGP_CameraUpdatePosition(&scene->cam, &NewPos);
            }

            char additionalText[512];
            RGP_StringFormat(additionalText, 512, "Zoom : %f", scene->cam.zoom);
            RGP_EditorGUIFieldSubtitle(ctx, additionalText, NK_TEXT_LEFT);

            RGP_StringFormat(additionalText, 512, "Point Count : %d", scene->pointCount);
            RGP_EditorGUIFieldSubtitle(ctx, additionalText, NK_TEXT_LEFT);

            RGP_StringFormat(additionalText, 512, "Arc Count : %d", scene->arcCount);
            RGP_EditorGUIFieldSubtitle(ctx, additionalText, NK_TEXT_LEFT);

            RGP_StringFormat(additionalText, 512, "Draw Call : %lld", scene->drawCallStatAmount);
            RGP_EditorGUIFieldSubtitle(ctx, additionalText, NK_TEXT_LEFT);

            nk_group_end(ctx);
        }
        RGP_EditorGUIFieldRowEnd(ctx);

        nk_end(ctx);
    }

    pthread_mutex_lock(&scene->graphMtx);
    int32_t count = RGP_ListGetCount(scene->currentPlayers);

    static const float playerInfoMenuHeight = 150.f;
    static const float playerInfoMenuWidth = 240.f;

    RGP_EditorGUIFieldAnimPanelStart(ctx, &playerInfoAnimMenu, playerInfoMenuHeight, 3 * playerInfoMenuHeight);
    RGP_EditorGUIFieldAnimPanelPushCtx(ctx, scene, &playerInfoAnimMenu, count > 0);

    if (nk_begin(ctx, "Active Players Info",
                nk_rect(ctxWindow->width - playerInfoMenuWidth - s->window.border / 2.f, s->window.border / 2.f,
                    playerInfoMenuWidth, playerInfoAnimMenu.height),
                NK_WINDOW_BORDER | NK_WINDOW_TITLE | NK_WINDOW_NO_SCROLLBAR))
    {

        if(count > 0)
        {
            struct nk_vec2 size = nk_window_get_content_region_size(ctx);
            RGP_EditorGUIFieldRowCenteredStart(ctx, &rowField, 1, size.y - s->window.group_padding.y * 2, 10);

            RGP_EditorGUIFieldRowCenteredPushWidget(ctx, &rowField);

            if(nk_group_begin(ctx, "Player lists", NK_WINDOW_BORDER | NK_WINDOW_SCROLL_AUTO_HIDE))
            {
                RGP_EditorFieldCenteredRow_t listRow;
                RGP_EditorGUIFieldRowCenteredStart(ctx, &listRow, 1, 15, 10);

                char playerState[64];
                for(int32_t i = 0; i < count; ++i)
                {
                    RGP_EditorGUIFieldRowCenteredPushWidget(ctx, &listRow);

                    RGP_StringFormat(playerState, RGP_GRAPH_PLAYER_INFO_LEN, "%s it:%d | %s", scene->currentPlayers[i]->name, scene->currentPlayers[i]->itCount, scene->currentPlayers[i]->additionalInfo);
                    RGP_EditorGUIFieldText(ctx, playerState, NK_TEXT_LEFT);
                }

                RGP_EditorGUIFieldRowEnd(ctx);
                nk_group_end(ctx);
            }

            RGP_EditorGUIFieldRowEnd(ctx);
        }


        nk_end(ctx);

    }

    RGP_EditorGUIFieldAnimPanelEnd(ctx, &playerInfoAnimMenu);

    pthread_mutex_unlock(&scene->graphMtx);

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

void RGP_EditorGUIShutdown(RGP_EditorScene_t* scene)
{
}

