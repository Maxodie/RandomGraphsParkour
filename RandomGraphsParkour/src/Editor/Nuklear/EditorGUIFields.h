#pragma once
#include "Editor/GraphData.h"

void RGP_EditorGUIFieldPushDefaultStyle(struct nk_context* ctx);
void RGP_EditorGUIFieldPopDefaultStyle(struct nk_context* ctx);

void RGP_EditorGUIFieldSlider(struct nk_context* ctx, const char* title, float rowWidth, float min, float* value, float max, float step);

void RGP_EditorGUIFieldFloatInput(struct nk_context* ctx, const char* title, float width, float min, float* value, float max);
void RGP_EditorGUIFieldVec2Input(struct nk_context* ctx, const char* titleX, const char* titleY, float width, float min, float* x, float* y, float max);

void RGP_EditorGUIFieldColorInput(struct nk_context* ctx, const char* title, ILDA_vector3f* color, float width);
