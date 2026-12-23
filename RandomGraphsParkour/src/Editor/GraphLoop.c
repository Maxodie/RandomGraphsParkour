#include "Editor/GraphLoop.h"
#include "Editor/GraphParkour.h"
#include <unistd.h>
#include "Editor/Nuklear/EditorGUI.h"

#include "Application.h"
#include "Renderer/Camera.h"
#include "Renderer/Renderer.h"
#include "Utils/List.h"

void RGP_EditorInit(RGP_EditorScene_t* scene)
{
    scene->isRunning = 1;
    scene->graphPoints = NULL;//should be initialized somewhere
    scene->mouseBtn[0] = 0;
    scene->mouseBtn[1] = 0;
    scene->arcProb = 0.5f;
    scene->parkoursUpdateDelay = 1.0f;
    scene->defaultArcColor = (ILDA_vector3f){ .x = .7f, .y = 0.3f, .z = 0.3f };
    scene->markedArcColor = (ILDA_vector3f){ .x = 0.14f, .y = 0.58f, .z = 0.79f };
    scene->defaultPointColor = (ILDA_vector3f){ .x = 0.3f, .y = 0.3f, .z = 1.f };
    scene->currentPointItColor = (ILDA_vector3f){ .x = 0.63f, .y = 0.14, .z = 0.79f };
    scene->currentParkours = RGP_ListInit(2, *scene->currentParkours);

    pthread_mutex_init(&scene->graphMtx, NULL);

    RGP_CameraInit(&scene->cam, -1.f, 10.f, scene->app->window.width, scene->app->window.height);
    ILDA_vector3f position = (ILDA_vector3f){ 2.0f, 0.0f, 0.0f };
    RGP_CameraUpdatePosition(&scene->cam, &position);
    RGP_CameraZoom(&scene->cam, 1.5f);

    RGP_ApplicationWorkerInfo_t applicationWorkerGUI =
    {
        .initCallback = NULL,
        .eventCallback = (RGP_WindowEventCallback_t)RGP_EditorGUIEvent,
        .updateCallback = (RGP_RoutineFunc_t)RGP_EditorUpdateGUI,
        .shutdownCallback = (RGP_RoutineFunc_t)RGP_EditorGUIShutdown,
        .data = scene,
        .needsThread = 1
    };
    RGP_AppAddWorker(scene->app, &applicationWorkerGUI);

    RGP_LOG_SUCCESS("Editor initialized");
}

void RGP_EditorShutdown(RGP_EditorScene_t* scene)
{
    pthread_mutex_lock(&scene->graphMtx);
    RGP_GraphDestroy(scene);

    RGP_ListDelete(scene->currentParkours);//parkours are going to be shutdown as workers
    pthread_mutex_unlock(&scene->graphMtx);

    RGP_CameraShutdown(&scene->cam);

    pthread_mutex_destroy(&scene->graphMtx);

    RGP_LOG_SUCCESS("Editor shutdowned");
}

Bool RGP_EditorEvent(RGP_EditorScene_t* scene, RPG_WindowEventType type, void* eventData)
{
    return 0;
}

void RGP_EditorUpdate(RGP_EditorScene_t* scene)
{
    RGP_Application_t* app = scene->app;

    static const ILDA_vector3f textColor = {0.0f, 1.0f, 0.0f};
    static const float textSize = 0.001f;
    static const float lineWidth = 0.02f;
    static const float pointWidth = 0.2f;
    static const float textPositionAlongLine = 0.25f;
    static const float crossingLineOffset = pointWidth / 5.f;
    char text[64];

    RGP_RendererBegin(&app->rdrD, &scene->cam);

    if(scene->graphPoints == NULL)
    {
        scene->drawCallStatAmount = scene->app->rdrD.drawCallCountPerUpdate;
        return;
    }

    for(int32_t i = 0; i < scene->arcCount; ++i)
    {
        ILDA_vector3f locationOffset = { .x = 0, .y = 0, .z = 0 };

        RGP_GraphArc_t* arc = &scene->arcs[i];
        RGP_GraphPoint_t* end = RGP_GraphGetPointByID(scene, arc->end);
        RGP_GraphPoint_t* start = RGP_GraphGetPointByID(scene, arc->start);

        for(uint32_t j = 0; j < end->nextCount; ++j)
        {
            RGP_GraphArc_t* nextArcEnd = RGP_GraphGetArcByID(scene, end->nexts[j]);
            if(nextArcEnd && arc->start == nextArcEnd->end)
            {
                ILDA_vector3f dir = end->position;
                ILDA_vector3f_sub(&dir, &start->position);
                dir = ILDA_vector3f_normalize(&dir);

                locationOffset = (ILDA_vector3f){ -dir.y, dir.x, 0 };
                ILDA_vector3f_mul(&locationOffset, crossingLineOffset);
                break;
            }
        }

        ILDA_vector3f finalStart = start->position;
        ILDA_vector3f_add(&finalStart, &locationOffset);
        ILDA_vector3f finalEnd = end->position;
        ILDA_vector3f_add(&finalEnd, &locationOffset);

        RGP_LineData_t data =
        {
            .position1 = &finalStart,
            .position2 = &finalEnd,
            .width = lineWidth
        };
        RGP_RendererDrawLine(&app->rdrD, &data, &arc->color, arc->isDirected);

        if(arc->isWeigthed)
        {
            ILDA_vector3f weightPoint = ILDA_vector3f_lerp(&finalStart, &finalEnd, textPositionAlongLine);
            RGP_PointData_t data =
            {
                .position = &weightPoint,
                .size = pointWidth / 1.5f
            };
            RGP_RendererDrawPoint(&app->rdrD, &data, &arc->color);
        }
    }

    for(RGP_GraphPointID_t i = 0; i < scene->pointCount; ++i)
    {
        RGP_PointData_t data =
        {
            .position = &scene->graphPoints[i].position,
            .size = pointWidth
        };
        RGP_RendererDrawPoint(&app->rdrD, &data, &scene->graphPoints[i].color);
    }

    //Text rendering

    for(RGP_GraphPointID_t i = 0; i < scene->arcCount; ++i)
    {
        if(!scene->arcs[i].isWeigthed)
        {
            continue;
        }

        ILDA_vector3f locationOffset = { .x = 0, .y = 0, .z = 0 };

        RGP_GraphArc_t* arc = &scene->arcs[i];
        RGP_GraphPoint_t* end = RGP_GraphGetPointByID(scene, arc->end);
        RGP_GraphPoint_t* start = RGP_GraphGetPointByID(scene, arc->start);

        for(uint32_t j = 0; j < end->nextCount; ++j)
        {
            RGP_GraphArc_t* nextArcEnd = RGP_GraphGetArcByID(scene, end->nexts[j]);
            if(nextArcEnd && arc->start == nextArcEnd->end)
            {
                ILDA_vector3f dir = end->position;
                ILDA_vector3f_sub(&dir, &start->position);
                dir = ILDA_vector3f_normalize(&dir);

                locationOffset = (ILDA_vector3f){ -dir.y, dir.x, 0 };
                ILDA_vector3f_mul(&locationOffset, crossingLineOffset);
                break;
            }
        }

        ILDA_vector3f finalStart = start->position;
        ILDA_vector3f_add(&finalStart, &locationOffset);
        ILDA_vector3f finalEnd = end->position;
        ILDA_vector3f_add(&finalEnd, &locationOffset);

        RGP_StringFormat(text, sizeof(text), "%d", scene->arcs[i].valueA);

        ILDA_vector3f weightPoint = ILDA_vector3f_lerp(&finalStart, &finalEnd, textPositionAlongLine);
        RGP_PointData_t data =
        {
            .position = &weightPoint,
            .size = pointWidth / 1.5f
        };
        RGP_RendererDrawPointCenteredText(&app->rdrD, NULL, &data, &textColor, text, textSize);
    }

    for(RGP_GraphPointID_t i = 0; i < scene->pointCount; ++i)
    {
        RGP_PointData_t pointData =
        {
            .position = &scene->graphPoints[i].position,
            .size = pointWidth
        };

        RGP_RendererDrawPointCenteredText(&app->rdrD, NULL, &pointData, &textColor, scene->graphPoints[i].value, textSize);
    }

    RGP_RendererEnd(&app->rdrD, 0);

    //setup draw stats
    scene->drawCallStatAmount = scene->app->rdrD.drawCallCountPerUpdate;
}
