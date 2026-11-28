#include "Editor/GraphData.h"
#include "Core.h"

void RGP_GraphGeneratorProcess(RGP_EditorScene_t* scene)
{
    if(scene->graphPoints != NULL)
    {
        RGP_GraphDestroy(scene);
    }
    RGP_GraphGenerate(scene, 10, 1, 1);
}

RGP_GraphPoint_t* RGP_GraphGetPointByID(RGP_EditorScene_t* scene, RGP_GraphListID_t id)
{
    RGP_ASSERT(scene != NULL, "scene must not be NULL");
    RGP_ASSERT(id < scene->pointCount, "the point a id %zu is superior than the count %zu", id, scene->pointCount);

    return &scene->graphPoints[id];
}

RGP_GraphArc_t* RGP_GraphGetArcByID(RGP_EditorScene_t* scene, RGP_GraphListID_t id)
{
    RGP_ASSERT(scene != NULL, "scene must not be NULL");
    RGP_ASSERT(id < scene->arcCount, "the point a id %zu is superior than the count %zu", id, scene->arcCount);

    return &scene->arcs[id];
}

void RGP_GraphAddPoint(RGP_EditorScene_t* scene, ILDA_vector3f* position, ILDA_vector3f* color, char value[RGP_GRAP_HOINT_VALUE_SIZE])
{
    RGP_ASSERT(scene != NULL, "scene must not be NULL");
    RGP_ASSERT(position != NULL, "position must not be NULL");
    RGP_ASSERT(color != NULL, "color must not be NULL");

    size_t id = RGP_ListAddUb(scene->graphPoints);
    RGP_GraphPoint_t* point = &scene->graphPoints[id];
    point->id = id;
    point->position = *position;
    point->color = *color;
    strcpy(point->value, value);

    point->nexts = RGP_ListInit(2, *point->nexts);
    point->nextCount = 0;
}

void RGP_GraphAddConnection(RGP_EditorScene_t* scene, RGP_GraphListID_t a, RGP_GraphListID_t b, Bool directed, Bool weighted, int value, ILDA_vector3f* color)
{
    RGP_ASSERT(scene != NULL, "scene must not be NULL");
    RGP_ASSERT(a < scene->pointCount, "the point a id %zu is superior than the count %zu", a, scene->pointCount);
    RGP_ASSERT(b < scene->pointCount, "the point b id %zu is superior than the count %zu", a, scene->pointCount);

    size_t id = RGP_ListAddUb(scene->arcs);
    RGP_GraphArc_t* arc = &scene->arcs[id];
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

void RGP_GraphGenerate(RGP_EditorScene_t* scene, uint32_t pointAmount, Bool canHaveCircuit, Bool isWeigthed)
{
    RGP_ASSERT(scene != NULL, "scene must not be NULL");
    RGP_ASSERT(pointAmount > 0, "the point amount must be > 0");

    scene->arcs = RGP_ListInit(pointAmount, *scene->arcs);

    scene->graphPoints = RGP_ListInit(pointAmount, *scene->graphPoints);
    scene->arcs = RGP_ListInit(pointAmount - 1, *scene->arcs);

    size_t colSize = pointAmount / 2;
    for(size_t i = 0; i < pointAmount; ++i)
    {
        float x = i % colSize;
        float y = floor(i / (float)colSize);

        char value[RGP_GRAP_HOINT_VALUE_SIZE];
        sprintf(scene->graphPoints[i].value, "%zu", i);
        ILDA_vector3f position = { .x = x, .y = -y, .z = 0.0f};
        ILDA_vector3f color = { .x = 1, .y = 0.3f, .z = 0.3f};
        RGP_GraphAddPoint(scene, &position, &color, value);
    }
    scene->pointCount = pointAmount;

    ILDA_vector3f color = { .x = 0.3f, .y = 0.3f, .z = 1.f };
    for(size_t i = 1; i < pointAmount; ++i)
    {
        RGP_GraphAddConnection(scene, i - 1, i,
                1, 1, ILDA_randomi(0, 20), &color);
    }

    for(size_t i = 2; i < pointAmount - 1; ++i)
    {
        RGP_GraphAddConnection(scene, i + 1, i,
                1, 1, ILDA_randomi(0, 20), &color);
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
