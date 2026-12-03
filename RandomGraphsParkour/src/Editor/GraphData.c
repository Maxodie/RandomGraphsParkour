#include "Editor/GraphData.h"
#include "Core.h"

void RGP_GraphGeneratorProcess(RGP_EditorScene_t* scene)
{
    if(scene->graphPoints != NULL)
    {
        RGP_GraphDestroy(scene);
    }

    ILDA_vector3f pointColor = { .x = 0.3f, .y = 0.3f, .z = 1.f };
    ILDA_vector3f arcColor = { .x = 0.1f, .y = 0.3f, .z = 0.3f };
    // RGP_GraphGenerate(scene, 10, &arcColor, &pointColor, 1, 1, 0.2f);
    RGP_GraphGenerate(scene, 15, &arcColor, &pointColor, 1, 1, 1.f);
}

RGP_GraphPoint_t* RGP_GraphGetPointByID(RGP_EditorScene_t* scene, RGP_GraphListID_t id)
{
    RGP_ASSERT(scene != NULL, "scene must not be NULL");

    for(size_t i = 0; i < scene->pointCount; ++i)
    {
        if(scene->graphPoints[i].id == id)
        {
            return &scene->graphPoints[id];
        }
    }

    return NULL;
}

RGP_GraphArc_t* RGP_GraphGetArcByID(RGP_EditorScene_t* scene, RGP_GraphListID_t id)
{
    RGP_ASSERT(scene != NULL, "scene must not be NULL");

    for(size_t i = 0; i < scene->arcCount; ++i)
    {
        if(scene->arcs[i].id == id)
        {
            return &scene->arcs[id];
        }
    }

    return NULL;
}

RGP_GraphPoint_t* RGP_GraphGetPointByPosition(RGP_EditorScene_t* scene, const ILDA_vector3f pos, float precision)
{
    for(size_t i = 0; i < scene->pointCount; ++i)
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

void RGP_GraphAddPoint(RGP_EditorScene_t* scene, ILDA_vector3f* position, const ILDA_vector3f* color, char value[RGP_GRAP_HOINT_VALUE_SIZE])
{
    RGP_ASSERT(scene != NULL, "scene must not be NULL");
    RGP_ASSERT(position != NULL, "position must not be NULL");
    RGP_ASSERT(color != NULL, "color must not be NULL");

    size_t id = RGP_ListAddUb(scene->graphPoints);
    RGP_GraphPoint_t* point = &scene->graphPoints[id];
    point->id = id;//only works because i don't delete anything rn
    point->position = *position;
    point->color = *color;
    strcpy(point->value, value);

    point->nexts = RGP_ListInit(2, *point->nexts);
    point->nextCount = 0;
}

void RGP_GraphAddConnection(RGP_EditorScene_t* scene, RGP_GraphListID_t a, RGP_GraphListID_t b, Bool directed, Bool weighted, int value, const ILDA_vector3f* color)
{
    RGP_ASSERT(scene != NULL, "scene must not be NULL");
    RGP_ASSERT(RGP_GraphGetPointByID(scene, a) != NULL, "the point a id %zu does not exists");
    RGP_ASSERT(RGP_GraphGetPointByID(scene, b) != NULL, "the point b id %zu does not exists");

    size_t id = RGP_ListAddUb(scene->arcs);
    RGP_GraphArc_t* arc = &scene->arcs[id];
    arc->id = id;//only works because i don't delete anything rn
    arc->value = value;
    arc->color = *color;
    arc->isDirected = directed;
    arc->isWeigthed = weighted;
    arc->start = a;
    arc->end = b;
    ++scene->arcCount;

    RGP_GraphPoint_t* point = &scene->graphPoints[a];
    RGP_ListAddCpy(point->nexts, &id);
    ++point->nextCount;
}

void RGP_GraphGenerate(RGP_EditorScene_t* scene, uint32_t pointAmount, const ILDA_vector3f* arcColor, const ILDA_vector3f* pointColor, Bool canHaveCircuit, Bool isWeigthed, float arcProb)
{
    RGP_ASSERT(scene != NULL, "scene must not be NULL");
    RGP_ASSERT(pointColor != NULL, "pointColor must not be NULL");
    RGP_ASSERT(pointAmount > 0, "the point amount must be > 0");

    scene->arcs = RGP_ListInit(pointAmount, *scene->arcs);

    scene->graphPoints = RGP_ListInit(pointAmount, *scene->graphPoints);
    scene->arcs = RGP_ListInit(pointAmount - 1, *scene->arcs);

    size_t colSize = floor(pointAmount / 3.0f);
    for(uint32_t i = 0; i < pointAmount; ++i)
    {
        float x = i % colSize;
        float y = floor(i / (float)colSize);

        char value[RGP_GRAP_HOINT_VALUE_SIZE];
        sprintf(value, "%c", (char)i + 65);
        ILDA_vector3f position = { .x = x, .y = -y, .z = 0.0f};
        RGP_GraphAddPoint(scene, &position, pointColor, value);
    }
    scene->pointCount = pointAmount;

#define RGP_DIRECTION_AMOUNT 8
    int64_t directions[8] =
    {
        //left, right, up, down
        -1, 1, -colSize, colSize
            -colSize + 1, -colSize - 1, colSize + 1, colSize - 1
    };

    for(uint32_t i = 0; i < pointAmount; ++i)
    {
        uint32_t x = scene->graphPoints[i].position.x;
        uint8_t arcAmount = 0;

        for(uint8_t j = 0; j < RGP_DIRECTION_AMOUNT; ++j)
        {
            float rand = ILDA_randomf(0.0f, 1.0f);
            RGP_LOG_DEBUG("random num : %f", rand);
            if(rand <= arcProb || arcAmount == 0)
            {
                // if(i + directions[j] >= 0 && i + directions[j] < pointAmount && x + directions[j] >= 0)
                if(i + directions[j] >= 0 && i + directions[j] < pointAmount)
                {
                    RGP_GraphListID_t idEnd = idEnd = scene->graphPoints[i + directions[j]].id;
                    RGP_GraphAddConnection(scene, scene->graphPoints[i].id, idEnd,
                            1, 1, ILDA_randomi(0, 20), arcColor);
                    ++arcAmount;
                }
            }
        }
    }
}

void RGP_GraphDestroy(RGP_EditorScene_t* scene)
{
    RGP_ASSERT(scene != NULL, "scene must not be NULL");

    scene->arcCount = 0;
    scene->pointCount = 0;

    for(size_t i = 1; i < scene->pointCount; ++i)
    {
        RGP_ListDelete(scene->graphPoints[i].nexts);
    }

    RGP_ListDelete(scene->arcs);
    RGP_ListDelete(scene->graphPoints);
}
