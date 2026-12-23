#pragma once
#include "Editor/GraphData.h"
#include "nuklear.h"

typedef struct RGP_EditorFieldCenteredRow_s
{
    float widgetWidth;
    float spaceWidth;
    float height;
    int32_t widgetAmount;
    int32_t rowAmount;
} RGP_EditorFieldCenteredRow_t;

typedef struct RGP_EditorFieldAnimPanel_s
{
    float maxHeight;
    float height;
    float minHeight;
    float animSpeed;
    Bool isAnimInfoMenuOpen;
    Bool shouldBeOpen;
} RGP_EditorFieldAnimPanel_t;

void RGP_EditorGUIFieldPushDefaultStyle(struct nk_context* ctx);
void RGP_EditorGUIFieldPopDefaultStyle(struct nk_context* ctx);

void RGP_EditorGUIFieldSlider(struct nk_context* ctx, const char* title, float rowWidth, float min, float* value, float max, float step);

void RGP_EditorGUIFieldFloatInput(struct nk_context* ctx, const char* title, float width, float min, float* value, float max);
void RGP_EditorGUIFieldVec2Input(struct nk_context* ctx, const char* titleX, const char* titleY, float width, float min, float* x, float* y, float max);

void RGP_EditorGUIFieldColorInput(struct nk_context* ctx, const char* title, ILDA_vector3f* color, float width);

void RGP_EditorGUIFieldRowCenteredStart(struct nk_context* ctx, RGP_EditorFieldCenteredRow_t* outField, int32_t rowAmount, float height, float spaceWidth);
void RGP_EditorGUIFieldRowCenteredPushWidget(struct nk_context* ctx, RGP_EditorFieldCenteredRow_t* field);
void RGP_EditorGUIFieldRowEnd(struct nk_context* ctx);

void RGP_EditorGUIFieldTitle(struct nk_context* ctx, const char* title, enum nk_text_alignment alignment);
void RGP_EditorGUIFieldSubtitle(struct nk_context* ctx, const char* title, enum nk_text_alignment alignment);
void RGP_EditorGUIFieldText(struct nk_context* ctx, const char* title, enum nk_text_alignment alignment);

void RGP_EditorGUIFieldAnimPanelStart(struct nk_context* ctx, RGP_EditorFieldAnimPanel_t* outAnimInfo, float maxHeight, float speedFactor);
void RGP_EditorGUIFieldAnimPanelPushCtx(struct nk_context* ctx, RGP_EditorScene_t* scene, RGP_EditorFieldAnimPanel_t* animInfo);
void RGP_EditorGUIFieldAnimPanelUpdate(struct nk_context* ctx, RGP_EditorFieldAnimPanel_t* animInfo, Bool shouldBeOpen);
void RGP_EditorGUIFieldAnimPanelEnd(struct nk_context* ctx, RGP_EditorFieldAnimPanel_t* animInfo);
