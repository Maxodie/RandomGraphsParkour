#include "Editor/GraphData.h"
#include "Editor/GraphPlayer.h"
#include "Core.h"
#include "Log/Log.h"
#include "Utils/List.h"

static RGP_GraphPointID_t s_maxPointID = 0;
static RGP_GraphPointID_t s_maxArcID = 0;

static void RGP_GraphHandleDestroy(RGP_EditorScene_t* scene)
{
    RGP_ASSERT(scene != NULL, "scene must not be NULL");

    pthread_mutex_lock(&scene->graphMtx);

    if(scene->graphPoints != NULL)
    {
        RGP_GraphPlayerDisposeAllWorker(scene);
        RGP_GraphDestroy(scene);
    }

    pthread_mutex_unlock(&scene->graphMtx);
}

void RGP_GraphProcessGeneration(RGP_EditorScene_t* scene)
{
    RGP_ASSERT(scene != NULL, "scene must not be NULL");

    RGP_GraphHandleDestroy(scene);

    ILDA_vector3f pointColor = { .x = 0.3f, .y = 0.3f, .z = 1.f };
    ILDA_vector3f arcColor = { .x = .7f, .y = 0.3f, .z = 0.3f };

    pthread_mutex_lock(&scene->graphMtx);
    RGP_GraphGenerate(scene, 15, &arcColor, &pointColor, 1, 1, scene->arcProb);
    pthread_mutex_unlock(&scene->graphMtx);
}

void RGP_GraphProcessDestruction(RGP_EditorScene_t* scene)
{
    RGP_ASSERT(scene != NULL, "scene must not be NULL");

    RGP_GraphHandleDestroy(scene);
}

void RGP_GraphResetPlayers(RGP_EditorScene_t* scene)
{
    RGP_GraphPlayerDisposeAllWorker(scene);
    RGP_GraphResetColor(scene);
}

void RGP_GraphResetColor(RGP_EditorScene_t* scene)
{
    RGP_ASSERT(scene != NULL, "scene must not be NULL");

    pthread_mutex_lock(&scene->graphMtx);

    for(int32_t i = 0; i < scene->pointCount; ++i)
    {
        scene->graphPoints[i].color = scene->defaultPointColor;
    }

    for(int32_t i = 0; i < scene->arcCount; ++i)
    {
        scene->arcs[i].color = scene->defaultArcColor;
    }

    pthread_mutex_unlock(&scene->graphMtx);
}

void RGP_GraphFindShortestPath(RGP_EditorScene_t* scene, RGP_GraphPointID_t* shortestPred, RGP_GraphPointID_t* outList, RGP_GraphPointID_t target)
{
    RGP_ASSERT(scene != NULL, "scene must not be NULL");
    RGP_ASSERT(shortestPred != NULL, "shortestPred must not be NULL");
    RGP_ASSERT(outList != NULL, "outList must not be NULL");
    RGP_ASSERT(RGP_ListGetCount(shortestPred) == scene->pointCount, "shortestPred must contains every point of the graph once");
    RGP_ASSERT(RGP_GraphGetPointByID(scene, target) != NULL, "target must be a valid point");

    int32_t count = RGP_ListGetCount(shortestPred);
    RGP_ListAddCpy(outList, &target);

    RGP_GraphPointID_t lastPointFound = target;

    for(int32_t i = 0; i < count; ++i)
    {
        int32_t targetIt = RGP_GraphGetPointItByID(scene, lastPointFound);
        RGP_GraphPointID_t id = shortestPred[targetIt];
        lastPointFound = id;

        if(lastPointFound == RGP_GRAPH_INVALID_ID)
        {
            break;
        }

        RGP_ListAddCpy(outList, &id);
    }
}

RGP_GraphArc_t* RGP_GraphGetArcFromAToB(const RGP_EditorScene_t* scene, RGP_GraphPointID_t a, RGP_GraphPointID_t b)
{
    RGP_ASSERT(scene != NULL, "scene must not be NULL");

    RGP_GraphPoint_t* pointA = RGP_GraphGetPointByID(scene, a);
    RGP_GraphPoint_t* pointB = RGP_GraphGetPointByID(scene, a);

    for(int32_t i = 0; i < pointA->nextCount; ++i)
    {
        RGP_GraphArc_t* arc = RGP_GraphGetArcByID(scene, pointA->nexts[i]);
        if(arc->end == b)
        {
            return arc;
        }
    }

    return NULL;
}

RGP_GraphPoint_t* RGP_GraphGetPointByID(const RGP_EditorScene_t* scene, RGP_GraphPointID_t id)
{
    RGP_ASSERT(scene != NULL, "scene must not be NULL");

    int32_t i = RGP_GraphGetPointItByID(scene, id);
    if(i == RGP_GRAPH_INVALID_ID)
    {
        return NULL;
    }

    return &scene->graphPoints[i];
}

int32_t RGP_GraphGetPointItByID(const RGP_EditorScene_t* scene, RGP_GraphPointID_t id)
{
    RGP_ASSERT(scene != NULL, "scene must not be NULL");

    for(int32_t i = 0; i < scene->pointCount; ++i)
    {
        if(scene->graphPoints[i].id == id)
        {
            return i;
        }
    }

    RGP_LOG_WARNING("point not found at %d", id);
    return -1; //not an ID
}

RGP_GraphArc_t* RGP_GraphGetArcByID(const RGP_EditorScene_t* scene, RGP_GraphArcID_t id)
{
    RGP_ASSERT(scene != NULL, "scene must not be NULL");

    for(int32_t i = 0; i < scene->arcCount; ++i)
    {
        if(scene->arcs[i].id == id)
        {
            return &scene->arcs[i];
        }
    }

    RGP_LOG_WARNING("arc not found at %d", id);
    return NULL;
}

RGP_GraphPoint_t* RGP_GraphGetPointByPosition(const RGP_EditorScene_t* scene, const ILDA_vector3f pos, float precision)
{
    for(int32_t i = 0; i < scene->pointCount; ++i)
    {
        ILDA_vector3f dist = pos;
        ILDA_vector3f_sub(&dist, &scene->graphPoints[i].position);
        if(dist.x <= precision && dist.y <= precision)
        {
            return &scene->graphPoints[i];
        }
    }

    return NULL;
}

RGP_GraphPlayerData_t* RGP_GraphPlayerQueryDataByID(const RGP_EditorScene_t* scene, RGP_AppWorkerID id)
{
    int32_t i = RGP_GraphPlayerQueryItByID(scene, id);
    if(i == RGP_GRAPH_INVALID_ID)
    {
        return NULL;
    }

    return scene->currentPlayers[i];
}

int32_t RGP_GraphPlayerQueryItByID(const RGP_EditorScene_t* scene, RGP_AppWorkerID id)
{
    RGP_ASSERT(scene != NULL, "scene must not be NULL");
    RGP_ASSERT(scene->currentPlayers != NULL, "scene's parkours must not be NULL");

    int32_t count = RGP_ListGetCount(scene->currentPlayers);
    for(int32_t i = 0; i < count; ++i)
    {
        if(scene->currentPlayers[i]->id == id)
        {
            return i;
        }
    }

    return -1; //not an ID
}

RGP_GraphPointMark_t* RGP_GraphGenerateMarksList(const RGP_EditorScene_t* scene)
{
    RGP_ASSERT(scene != NULL, "scene must not be NULL");
    RGP_GraphPointMark_t* list = RGP_ListInit(scene->pointCount, *list);
    for(int32_t i = 0; i < scene->pointCount; ++i)
    {
        int32_t it = RGP_ListAddUb(list);
        list[it].id = scene->graphPoints[i].id;
        list[it].isMarked = 0;
    }

    return list;
}

void RGP_GraphClearMarksList(RGP_GraphPointMark_t* marks)
{
    RGP_ASSERT(marks != NULL, "marks must not be NULL");
    RGP_ListDelete(marks);
}

Bool RGP_GraphPointIsMarked(RGP_GraphPointMark_t* marks, RGP_GraphPointID_t id)
{
    RGP_ASSERT(marks != NULL, "marks must not be NULL");
    int32_t count = RGP_ListGetCount(marks);
    for(int32_t i = 0; i < count; ++i)
    {
        if(marks[i].id == id)
        {
            return marks[i].isMarked;
        }
    }

    return 0;
}

void RGP_GraphPointMarkPoint(RGP_GraphPointMark_t* marks, RGP_GraphPointID_t id)
{
    RGP_ASSERT(marks != NULL, "marks must not be NULL");
    int32_t count = RGP_ListGetCount(marks);
    for(int32_t i = 0; i < count; ++i)
    {
        if(marks[i].id == id)
        {
            marks[i].isMarked = 1;
            return;
        }
    }
}

void RGP_GraphAddPoint(RGP_EditorScene_t* scene, ILDA_vector3f* position, const ILDA_vector3f* color, char value[RGP_GRAPH_POINT_VALUE_SIZE])
{
    RGP_ASSERT(scene != NULL, "scene must not be NULL");
    RGP_ASSERT(position != NULL, "position must not be NULL");
    RGP_ASSERT(color != NULL, "color must not be NULL");

    int32_t id = RGP_ListAddUb(scene->graphPoints);
    RGP_GraphPoint_t* point = &scene->graphPoints[id];
    point->id = s_maxPointID++;
    point->position = *position;
    point->color = *color;
    strcpy(point->value, value);

    point->nexts = RGP_ListInit(2, *point->nexts);
    point->nextCount = 0;
}

void RGP_GraphRemovePoint(RGP_EditorScene_t* scene, RGP_GraphPointID_t id)
{
    RGP_ASSERT(scene != NULL, "scene must not be NULL");

    RGP_GraphPoint_t* point = RGP_GraphGetPointByID(scene, id);
    RGP_ASSERT(point != NULL, "the point id %zu does not exists");

    for(int32_t i = 0; i < scene->pointCount; ++i)
    {
        RGP_GraphPoint_t* point = &scene->graphPoints[i];
        if(point->id == id)
        {
            RGP_ListDelete(point->nexts);
            RGP_ListRemoveAt(scene->graphPoints, i, 1);
            --scene->pointCount;
            --i;
        }
        else
        {
            for(int32_t j = 0; j < point->nextCount; ++j)
            {
                RGP_GraphArc_t* nextPoint = RGP_GraphGetArcByID(scene, point->nexts[j]);
                RGP_ASSERT(nextPoint != NULL, "next point should not be NULL");
                if(nextPoint->start == id || nextPoint->end == id)
                {
                    RGP_ListRemoveAt(point->nexts, j, 1);
                    --point->nextCount;
                    --j;
                }
            }
        }
    }

    for(int32_t i = 0; i < scene->arcCount; ++i)
    {
        RGP_GraphArc_t* arc = &scene->arcs[i];
        if(arc->start == id || arc->end == id)
        {
            RGP_ListRemoveAt(scene->arcs, i, 1);
            --scene->arcCount;
            --i;
        }
    }
}

void RGP_GraphAddConnection(RGP_EditorScene_t* scene, RGP_GraphPointID_t a, RGP_GraphPointID_t b, Bool directed, Bool weighted, int32_t valueA, int32_t valueB, const ILDA_vector3f* color)
{
    RGP_ASSERT(scene != NULL, "scene must not be NULL");
    RGP_ASSERT(a != b, "cannot link the same point");
    RGP_ASSERT(RGP_GraphGetPointByID(scene, a) != NULL, "the point a id %zu does not exists");
    RGP_ASSERT(RGP_GraphGetPointByID(scene, b) != NULL, "the point b id %zu does not exists");

    int32_t i = RGP_ListAddUb(scene->arcs);
    RGP_GraphArc_t* arc = &scene->arcs[i];
    arc->id = s_maxArcID++;
    arc->valueA = valueA;
    arc->valueB = valueB;
    arc->color = *color;
    arc->isDirected = directed;
    arc->isWeigthed = weighted;
    arc->start = a;
    arc->end = b;
    ++scene->arcCount;

    RGP_GraphPoint_t* point = RGP_GraphGetPointByID(scene, a);
    RGP_ListAddCpy(point->nexts, &arc->id);
    ++point->nextCount;
}

Bool RGP_GraphIsPointConnected(RGP_EditorScene_t* scene, RGP_GraphPointID_t id)
{
    RGP_ASSERT(scene != NULL, "scene must not be NULL");
    RGP_ASSERT(RGP_GraphGetPointByID(scene, id) != NULL, "the point id %zu does not exists");

    for(int32_t i = 0; i < scene->arcCount; ++i)
    {
        if(scene->arcs[i].end == id || scene->arcs[i].start == id)
        {
            return 1;
        }
    }
    return 0;
}

Bool RGP_GraphIsBothPointsConnected(RGP_EditorScene_t* scene, RGP_GraphPointID_t a, RGP_GraphPointID_t b)
{
    RGP_ASSERT(scene != NULL, "scene must not be NULL");

    for(int32_t i = 0; i < scene->arcCount; ++i)
    {
        RGP_GraphArc_t* arc = &scene->arcs[i];
        if(arc->start == a && arc->end == b || arc->start == b && arc->end == a)
        {
            return 1;
        }
    }

    return 0;
}


//return the ID of the unconnected point otherwise return RGP_GRAPH_INVALID_ID if the graph is fully connexe
RGP_GraphPointID_t RGP_GraphConnexeState(RGP_EditorScene_t* scene)
{
    RGP_ASSERT(scene != NULL, "scene must not be NULL");
    RGP_ASSERT(scene->graphPoints != NULL, "graph must have been generated");

    RGP_GraphPoint_t* current = &scene->graphPoints[0];
    RGP_GraphPoint_t** stack = RGP_ListInit(scene->pointCount, *stack);
    RGP_ListAddCpy(stack, &current);
    RGP_GraphPointMark_t* marks = RGP_GraphGenerateMarksList(scene);

    while(RGP_ListGetCount(stack) > 0)
    {
        current = stack[RGP_ListGetCount(stack) - 1];
        int32_t i = RGP_GraphGetPointItByID(scene, current->id);
        RGP_ASSERT(i != RGP_GRAPH_INVALID_ID, "graph point id should not be invalid here");

        marks[i].isMarked = 1;

        RGP_ListRemoveLast(stack);
        for(int32_t j = 0; j < scene->arcCount; ++j)
        {
            RGP_GraphArc_t* arc = &scene->arcs[j];
            if(!marks[RGP_GraphGetPointItByID(scene, arc->end)].isMarked && arc->start == current->id)
            {
                RGP_ListAddCpyR(stack, RGP_GraphGetPointByID(scene, arc->end));
            }
            else if(!marks[RGP_GraphGetPointItByID(scene, arc->start)].isMarked && arc->end == current->id)
            {
                RGP_ListAddCpyR(stack, RGP_GraphGetPointByID(scene, arc->start));
            }
        }
    }

    RGP_GraphPointID_t isConnexe = RGP_GRAPH_INVALID_ID;
    for(int32_t i = 0; i < scene->pointCount; ++i)
    {
        if(!marks[i].isMarked)
        {
            isConnexe = marks[i].id;
            break;
        }
    }

    RGP_GraphClearMarksList(marks);

    return isConnexe;
}

float RGP_GraphGetAppDeltaTime(RGP_EditorScene_t* scene)
{
    RGP_ASSERT(scene != NULL, "scene must not be NULL");
    RGP_ASSERT(scene->app != NULL, "scene app ctx must not be NULL");
    return scene->app->deltaTime;
}

void RGP_GraphGenerate(RGP_EditorScene_t* scene, uint32_t pointAmount, const ILDA_vector3f* arcColor, const ILDA_vector3f* pointColor, Bool canHaveCircuit, Bool isWeigthed, float arcProb)
{
    RGP_ASSERT(scene != NULL, "scene must not be NULL");
    RGP_ASSERT(pointColor != NULL, "pointColor must not be NULL");
    RGP_ASSERT(pointAmount > 0, "the point amount must be > 0");

    scene->arcs = RGP_ListInit(pointAmount, *scene->arcs);

    scene->graphPoints = RGP_ListInit(pointAmount, *scene->graphPoints);
    scene->arcs = RGP_ListInit(pointAmount - 1, *scene->arcs);
    scene->arcCount = 0;

    static const float s_lineAmount = 3.f;
    static const float s_canAttachMaxDistance = 1.5f;

    srand(time(NULL));

    //Init default points
    int32_t colSize = floor(pointAmount / s_lineAmount);
    for(uint32_t i = 0; i < pointAmount; ++i)
    {
        float x = i % colSize + ILDA_randomf(-0.3f, 0.3f);
        float y = floor(i / (float)colSize) + ILDA_randomf(-0.3f, 0.3f);

        char value[RGP_GRAPH_POINT_VALUE_SIZE];
        sprintf(value, "%c", (char)i + 65);
        ILDA_vector3f position = { .x = x, .y = -y, .z = 0.0f};
        RGP_GraphAddPoint(scene, &position, pointColor, value);
    }
    scene->pointCount = pointAmount;

    //setup first connection pass
    int64_t directions[3] =
    {
        -1, 0, 1,
    };

    for(uint32_t i = 0; i < pointAmount; ++i)
    {
        uint32_t x = i % colSize;
        uint32_t y = floor(i / (float)colSize);

        for(uint8_t j = 0; j < 3; ++j)
        {
            for(uint8_t k = 0; k < 3; ++k)
            {
                if(directions[j] == 0 && directions[k] == 0)
                {
                    continue;
                }

                float rand = ILDA_randomf(0.0f, 1.0f);
                if(rand <= arcProb)
                {
                    int64_t posID = directions[j] + i + directions[k] * colSize;
                    int64_t posX = directions[j] + x;
                    int64_t posY = directions[k] + y;
                    if((posID >= 0 && posID < pointAmount) && (posX >= 0 && posX < colSize && posY >= 0 && posY <= s_lineAmount))
                    {
                        RGP_GraphPointID_t idEnd = idEnd = scene->graphPoints[posID].id;
                        RGP_GraphAddConnection(scene, scene->graphPoints[i].id, idEnd,
                                1, 1, ILDA_randomi(0, 20), 0, arcColor);
                    }
                }
            }
        }
    }

    // remove points that are alone
    // for(int32_t i = 0; i < scene->pointCount; ++i)
    // {
    //     RGP_GraphPoint_t* point = &scene->graphPoints[i];
    //     if(!RGP_GraphIsPointConnected(scene, point->id))
    //     {
    //         RGP_GraphRemovePoint(scene, point->id);
    //         --i;
    //     }
    // }

    //ensure the graph is connexe
    RGP_GraphPointID_t id;
    while((id = RGP_GraphConnexeState(scene)) != RGP_GRAPH_INVALID_ID)
    {
        RGP_GraphPoint_t* point = RGP_GraphGetPointByID(scene, id);
        RGP_LOG_TRACE("graph not connexe at point id : %d, value : %s", point->id, point->value);
        Bool isConnected = 0;
        for(int32_t i = 0; i < scene->pointCount; ++i)
        {
            RGP_GraphPoint_t* point = &scene->graphPoints[i];
            if(point->id == id)
            {
                continue;
            }

            RGP_GraphPoint_t* unConnectedPoint = RGP_GraphGetPointByID(scene, id);
            ILDA_vector3f dif = point->position;
            ILDA_vector3f_sub(&dif, &unConnectedPoint->position);
            float dist = ILDA_vector3f_length(&dif);

            if(!RGP_GraphIsBothPointsConnected(scene, id, point->id) && dist <= s_canAttachMaxDistance)
            {
                RGP_LOG_TRACE("successfully generated graph connection with id : %d, value %s", point->id, point->value);
                RGP_GraphAddConnection(scene, point->id, id,
                        1, 1, ILDA_randomi(0, 20), 0, arcColor);
                isConnected = 1;
                break;
            }
        }

        if(!isConnected)
        {
            RGP_LOG_TRACE("point could not be handled, remove id : %d", id);
            RGP_GraphRemovePoint(scene, id);
        }
    }

    RGP_LOG_SUCCESS("graph generation finished, point : %d, arcs : %d", scene->pointCount, scene->arcCount);
}

void RGP_GraphDestroy(RGP_EditorScene_t* scene)
{
    RGP_ASSERT(scene != NULL, "scene must not be NULL");

    scene->arcCount = 0;
    scene->pointCount = 0;
    if(scene->graphPoints == NULL)
    {
        return;
    }

    for(int32_t i = 1; i < scene->pointCount; ++i)
    {
        RGP_ListDelete(scene->graphPoints[i].nexts);
    }

    RGP_ListDelete(scene->arcs);
    RGP_ListDelete(scene->graphPoints);
}
