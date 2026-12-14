#include "Editor/GraphParkour.h"
#include "Editor/GraphData.h"

struct RGP_GraphParkourData_s
{
    RGP_GraphPointID_t currentP;
    RGP_GraphPointMark_t* marks;
    ILDA_vector3f markedColor;
};

RGP_GraphParkourData_t* RGP_GraphParkourCreate()
{
    RGP_GraphParkourData_t* data = malloc(sizeof(*data));
    RGP_ASSERT(data != NULL, "failed to allocate data for parkour");
    return data;
}

void RGP_GraphParkourDestroy(RGP_GraphParkourData_t* data)
{
    RGP_ASSERT(data != NULL, "data should not be NULL");
    free(data);
}

void RGP_GraphParkourInit(const RGP_EditorScene_t* scene, RGP_GraphParkourData_t* data, const ILDA_vector3f* markedColor)
{
    RGP_ASSERT(scene != NULL, "scene must not be NULL");

    data->marks = RGP_GraphGenerateMarksList(scene);
    data->markedColor = *markedColor;
}

void RGP_GraphParkourShutdown(const RGP_EditorScene_t* scene, RGP_GraphParkourData_t* data)
{
    RGP_ASSERT(scene != NULL, "scene must not be NULL");
    RGP_ASSERT(data != NULL, "data must not be NULL");

    RGP_GraphClearMarksList(data->marks);
}

RGP_GraphPointID_t RGP_GraphParkourCurrentIt(RGP_GraphParkourData_t* data, RGP_GraphPointID_t id)
{
    RGP_ASSERT(data != NULL, "data must not be NULL");

    if(id >= 0)
    {
        data->currentP = id;
    }

    return data->currentP;
}

RGP_GraphPointMark_t* RGP_GraphParkourGetMarks(RGP_GraphParkourData_t* data)
{
    RGP_ASSERT(data != NULL, "data must not be NULL");
    return data->marks;
}

void RGP_GraphParkourMarkPoint(const RGP_EditorScene_t* scene, RGP_GraphParkourData_t* data, RGP_GraphPointID_t pointA, RGP_GraphPointID_t pointB)
{
    RGP_ASSERT(scene != NULL, "scene must not be NULL");
    RGP_ASSERT(data != NULL, "data must not be NULL");
    RGP_ASSERT(RGP_GraphGetPointByID(scene, pointA) != NULL, "pointA must not be invalid");
    RGP_ASSERT(RGP_GraphGetPointByID(scene, pointB) != NULL, "pointB must not be invalid");

    RGP_GraphPoint_t* a = RGP_GraphGetPointByID(scene, pointA);

    for(int32_t i = 0; i < a->nextCount; ++i)
    {
        RGP_GraphArc_t* arc = RGP_GraphGetArcByID(scene, a->nexts[i]);
        if(arc->end == pointB)
        {
            arc->color = data->markedColor;
            return;
        }
    }
}
