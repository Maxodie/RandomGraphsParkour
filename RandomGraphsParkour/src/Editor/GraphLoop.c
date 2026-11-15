#include "Editor/GraphLoop.h"
#include <unistd.h>
#include "Editor/EditorGUI.h"

#include "Application.h"
#include "Renderer/Camera.h"
#include "Renderer/Renderer.h"

void RGP_EditorInit(RGP_EditorScene_t* scene)
{
    scene->isRunning = 1;
    scene->graphPoints = NULL;//should be initialized somewhere

    RGP_CameraInit(&scene->cam, -1.f, 10.f, scene->app->window.width, scene->app->window.height);
    ILDA_vector3f position = (ILDA_vector3f){ 2.0f, 0.0f, 0.0f };
    RGP_CameraUpdatePosition(&scene->cam, &position);
    RGP_CameraZoom(&scene->cam, 1.5f);

    RGP_ApplicationWorker_t applicationWorkerGUI =
    {
        .initCallback = NULL,
        .updateCallback = (RGP_RoutineFunc_t)RGP_EditorUpdateGUI,
        .shutdownCallback = NULL,
        .data = scene,
        .needsThread = 1
    };
    RGP_AppAddWorker(scene->app, &applicationWorkerGUI);

    RGP_LOG_SUCCESS("Editor initialized");
}

void RGP_EditorShutdown(RGP_EditorScene_t* scene)
{
    RGP_CameraShutdown(&scene->cam);

    RGP_GraphDestroy(scene);

    RGP_LOG_SUCCESS("Editor shutdowned");
}

void RGP_EditorUpdate(RGP_EditorScene_t* scene)
{
    RGP_Application_t* app = scene->app;

    static const ILDA_vector3f textColor = {0.0f, 1.0f, 0.0f};
    static const float textSize = 0.001f;
    static const float lineWidth = 0.02f;
    static const float pointWidth = 0.2f;
    static const float crossingLineOffset = pointWidth / 5.f;
    char text[64];

    RGP_RendererBegin(&app->rdrD, &scene->cam);

    if(scene->graphPoints == NULL)
    {
        return;
    }

    for(size_t i = 0; i < scene->arcCount; ++i)
    {
        ILDA_vector3f locationOffset = { .x = 0, .y = 0, .z = 0 };
        for(uint32_t j = 0; j < scene->arcs[i].start->nextCount; ++j)
        {
            if(scene->arcs[i].start == scene->arcs[i].end->nexts[j]->end)
            {
                RGP_GraphPoint_t* otherStart = scene->arcs[i].start;
                RGP_GraphPoint_t* otherEnd = scene->arcs[i].end;
                ILDA_vector3f dir = otherEnd->position;
                ILDA_vector3f_sub(&dir, &otherStart->position);
                dir = ILDA_vector3f_normalize(&dir);

                ILDA_vector3f normal = { -dir.y, dir.x, 0 };
                ILDA_vector3f_mul(&normal, crossingLineOffset);
                ILDA_vector3f_add(&locationOffset, &normal);
                break;
            }
        }

        ILDA_vector3f finalStart = scene->arcs[i].start->position;
        ILDA_vector3f_add(&finalStart, &locationOffset);
        ILDA_vector3f finalEnd = scene->arcs[i].end->position;
        ILDA_vector3f_add(&finalEnd, &locationOffset);

        RGP_LineData_t data =
        {
            .position1 = &finalStart,
            .position2 = &finalEnd,
            .width = lineWidth
        };
        RGP_RendererDrawLine(&app->rdrD, &data, &scene->arcs[i].color, scene->arcs[i].isDirected);
    }

    for(size_t i = 0; i < scene->pointCount; ++i)
    {
        RGP_PointData_t data =
        {
            .position = &scene->graphPoints[i].position,
            .size = pointWidth
        };
        RGP_RendererDrawPoint(&app->rdrD, &data, &scene->graphPoints[i].color);
    }

    //Text rendering

    for(size_t i = 0; i < scene->arcCount; ++i)
    {
        if(!scene->arcs[i].isWeigthed)
        {
            continue;
        }

        ILDA_vector3f locationOffset = { .x = 0, .y = 0, .z = 0 };
        for(uint32_t j = 0; j < scene->arcs[i].start->nextCount; ++j)
        {
            RGP_GraphPoint_t* otherStart = scene->arcs[i].start->nexts[j]->start;
            if(scene->arcs[i].end == otherStart)
            {
                RGP_GraphPoint_t* otherEnd = scene->arcs[i].start->nexts[j]->end;
                ILDA_vector3f dir = otherEnd->position;
                ILDA_vector3f_sub(&dir, &otherStart->position);
                dir = ILDA_vector3f_normalize(&dir);

                ILDA_vector3f normal = { -dir.y, dir.x, 0 };
                ILDA_vector3f_mul(&normal, crossingLineOffset);
                ILDA_vector3f_add(&locationOffset, &normal);
                break;
            }
        }

        ILDA_vector3f finalStart = scene->arcs[i].start->position;
        ILDA_vector3f_add(&finalStart, &locationOffset);
        ILDA_vector3f finalEnd = scene->arcs[i].end->position;
        ILDA_vector3f_add(&finalEnd, &locationOffset);

        RGP_LineData_t data =
        {
            .position1 = &finalStart,
            .position2 = &finalEnd,
            .width = lineWidth
        };

        RGP_StringFormat(text, sizeof(text), "%d", scene->arcs[i].value);
        RGP_RendererDrawLineCenteredText(&app->rdrD, NULL, &data, &textColor, text, textSize);
    }

    for(size_t i = 0; i < scene->pointCount; ++i)
    {
        RGP_PointData_t pointData =
        {
            .position = &scene->graphPoints[i].position,
            .size = pointWidth
        };

        RGP_StringFormat(text, sizeof(text), "%d", scene->graphPoints[i].value);
        RGP_RendererDrawPointCenteredText(&app->rdrD, NULL, &pointData, &textColor, text, textSize);
    }

    RGP_RendererEnd(&app->rdrD, 0);

    //setup draw stats
    scene->drawCallStatAmount = scene->app->rdrD.drawCallCountPerUpdate;
}
