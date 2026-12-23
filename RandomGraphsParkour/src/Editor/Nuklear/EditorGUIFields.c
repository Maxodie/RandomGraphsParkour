#include "Editor/Nuklear/EditorGUIFields.h"
#include <nuklear.h>

void RGP_EditorGUIFieldPushDefaultStyle(struct nk_context* ctx)
{
    struct nk_style* s = &ctx->style;

    s->window.border = 4.f;
    s->window.group_padding = nk_vec2(0.0f, 5.0f);
    s->scrollh.padding = nk_vec2(0.0f, 0.0f);
    // s->window.group_border = 0;
    s->window.padding = nk_vec2(0.0f, 5.0f);

    // s->slider.padding = nk_vec2(10.f, 0.f);

    nk_style_push_color(ctx, &s->window.background, nk_rgba(193, 193, 193, 255));
    nk_style_push_color(ctx, &s->window.border_color, nk_rgba(165, 159, 128, 255));
    nk_style_push_color(ctx, &s->window.header.label_active, nk_rgba(15, 15, 15, 255));
    nk_style_push_color(ctx, &s->window.header.label_normal, nk_rgba(15, 15, 15, 255));
    nk_style_push_color(ctx, &s->window.header.label_hover, nk_rgba(15, 15, 15, 255));

    nk_style_push_color(ctx, &s->text.color, nk_rgba(15, 15, 15, 255));

    nk_style_push_color(ctx, &s->button.border_color, nk_rgba(91, 91, 91, 255));
    nk_style_push_color(ctx, &s->button.text_normal, nk_rgba(15, 15, 15, 255));
    nk_style_push_color(ctx, &s->button.text_hover, nk_rgba(15, 15, 15, 255));
    nk_style_push_color(ctx, &s->button.text_active, nk_rgba(15, 15, 15, 255));

    nk_style_push_style_item(ctx, &s->window.fixed_background, nk_style_item_color(nk_rgba(193, 193, 193, 255)));
    nk_style_push_style_item(ctx, &s->window.header.active, nk_style_item_color(nk_rgba(130, 124, 104, 255)));
    nk_style_push_style_item(ctx, &s->window.header.normal, nk_style_item_color(nk_rgba(130, 124, 104, 255)));
    nk_style_push_style_item(ctx, &s->window.header.hover, nk_style_item_color(nk_rgba(130, 124, 104, 255)));

    nk_style_push_style_item(ctx, &s->button.normal, nk_style_item_color(nk_rgba(173, 173, 173, 255)));
    nk_style_push_style_item(ctx, &s->button.hover, nk_style_item_color(nk_rgba(218, 218, 218, 255)));
    nk_style_push_style_item(ctx, &s->button.active, nk_style_item_color(nk_rgba(133, 164, 195, 255)));

    nk_style_push_style_item(ctx, &s->combo.normal, nk_style_item_color(nk_rgba(173, 173, 173, 255)));
    nk_style_push_style_item(ctx, &s->combo.hover, nk_style_item_color(nk_rgba(218, 218, 218, 255)));
    nk_style_push_style_item(ctx, &s->combo.active, nk_style_item_color(nk_rgba(133, 164, 195, 255)));
}

void RGP_EditorGUIFieldPopDefaultStyle(struct nk_context* ctx)
{
    nk_style_pop_style_item(ctx);
    nk_style_pop_style_item(ctx);
    nk_style_pop_style_item(ctx);
    nk_style_pop_style_item(ctx);
    nk_style_pop_style_item(ctx);
    nk_style_pop_style_item(ctx);
    nk_style_pop_style_item(ctx);
    nk_style_pop_style_item(ctx);
    nk_style_pop_style_item(ctx);
    nk_style_pop_style_item(ctx);

    nk_style_pop_color(ctx);
    nk_style_pop_color(ctx);
    nk_style_pop_color(ctx);
    nk_style_pop_color(ctx);
    nk_style_pop_color(ctx);
    nk_style_pop_color(ctx);
    nk_style_pop_color(ctx);
    nk_style_pop_color(ctx);
    nk_style_pop_color(ctx);
    nk_style_pop_color(ctx);
}

void RGP_EditorGUIFieldSlider(struct nk_context* ctx, const char* title, float rowWidth, float min, float* value, float max, float step)
{
    RGP_EditorFieldCenteredRow_t rowField;
    RGP_EditorGUIFieldRowCenteredStart(ctx, &rowField, 2, 30, 10);
    RGP_EditorGUIFieldRowCenteredPushWidget(ctx, &rowField);

    char arcProb[512];
    RGP_StringFormat(arcProb, 512, "%s%.1f", title, *value);

    nk_label(ctx, arcProb, NK_TEXT_LEFT);

    RGP_EditorGUIFieldRowCenteredPushWidget(ctx, &rowField);
    nk_slider_float(ctx, min, value, max, step);

    RGP_EditorGUIFieldRowEnd(ctx);
}

void RGP_EditorGUIFieldFloatInput(struct nk_context* ctx, const char* title, float width, float min, float* value, float max)
{
    nk_property_float(ctx, title, -FLT_MAX, value, FLT_MAX, 0.1f, 0.1f);
}

void RGP_EditorGUIFieldVec2Input(struct nk_context* ctx, const char* titleX, const char* titleY, float width, float min, float* x, float* y, float max)
{
    RGP_EditorFieldCenteredRow_t rowField;
    RGP_EditorGUIFieldRowCenteredStart(ctx, &rowField, 2, 30, 10);

    RGP_EditorGUIFieldRowCenteredPushWidget(ctx, &rowField);
    RGP_EditorGUIFieldFloatInput(ctx, titleX, width, min, x, max);

    RGP_EditorGUIFieldRowCenteredPushWidget(ctx, &rowField);
    RGP_EditorGUIFieldFloatInput(ctx, titleY, width, min, y, max);

    RGP_EditorGUIFieldRowEnd(ctx);
}

void RGP_EditorGUIFieldColorInput(struct nk_context* ctx, const char* title, ILDA_vector3f* color, float width)
{
    struct nk_colorf nkcolor = {.r = color->x, .g = color->y, .b = color->z, 1.f};
    struct nk_style* s = &ctx->style;

    RGP_EditorFieldCenteredRow_t rowField;
    RGP_EditorGUIFieldRowCenteredStart(ctx, &rowField, 2, 30, 10);
    RGP_EditorGUIFieldRowCenteredPushWidget(ctx, &rowField);

    nk_label(ctx, title, NK_TEXT_LEFT);

    RGP_EditorGUIFieldRowCenteredPushWidget(ctx, &rowField);
    if (nk_combo_begin_color(ctx, nk_rgb_cf(nkcolor), nk_vec2(240, 220)))
    {
        nk_layout_row_dynamic(ctx, 180, 1);
        nkcolor = nk_color_picker(ctx, nkcolor, NK_RGB);
        color->x = nkcolor.r;
        color->y = nkcolor.g;
        color->z = nkcolor.b;

        nk_layout_row_dynamic(ctx, 24, 1);
        nkcolor.r = nk_propertyf(ctx, "#R:", 0.0f, nkcolor.r, 1.0f, 0.01f, 0.005f);
        nkcolor.g = nk_propertyf(ctx, "#G:", 0.0f, nkcolor.g, 1.0f, 0.01f, 0.005f);
        nkcolor.b = nk_propertyf(ctx, "#B:", 0.0f, nkcolor.b, 1.0f, 0.01f, 0.005f);

        nk_combo_end(ctx);
    }
    RGP_EditorGUIFieldRowEnd(ctx);
}

void RGP_EditorGUIFieldRowCenteredStart(struct nk_context* ctx, RGP_EditorFieldCenteredRow_t* outField, int32_t rowAmount, float height, float spaceWidth)
{
    RGP_ASSERT(ctx != NULL, "ctx should not be NULL");
    RGP_ASSERT(outField != NULL, "outField should not be NULL");
    RGP_ASSERT(rowAmount > 0, "row amount should be > 0");
    struct nk_style* s = &ctx->style;
    struct nk_vec2 size = nk_window_get_content_region_size(ctx);

    outField->spaceWidth = (spaceWidth) / (size.x);
    outField->widgetWidth = (1.f - outField->spaceWidth * 2 - (s->window.spacing.x / size.x) * (rowAmount - 1)) / rowAmount;
    outField->widgetAmount = 0;
    outField->rowAmount = rowAmount;
    outField->height = height;
    nk_layout_row_begin(ctx, NK_DYNAMIC, height, rowAmount + 1);
    nk_layout_row_push(ctx, outField->spaceWidth);
    nk_spacing(ctx, 1);
}

void RGP_EditorGUIFieldRowCenteredPushWidget(struct nk_context* ctx, RGP_EditorFieldCenteredRow_t* field)
{
    if(field->widgetAmount >= field->rowAmount)
    {
        nk_layout_row_end(ctx);
        nk_layout_row_begin(ctx, NK_DYNAMIC, field->height, field->rowAmount + 1);
        nk_layout_row_push(ctx, field->spaceWidth);
        nk_spacing(ctx, 1);
       field->widgetAmount = 0;
    }
    ++field->widgetAmount;
    nk_layout_row_push(ctx, field->widgetWidth);
}

void RGP_EditorGUIFieldRowEnd(struct nk_context* ctx)
{
    nk_layout_row_end(ctx);
}

void RGP_EditorGUIFieldTitle(struct nk_context* ctx, const char* title, enum nk_text_alignment alignment)
{
    RGP_EditorFieldCenteredRow_t rowField;
    RGP_EditorGUIFieldRowCenteredStart(ctx, &rowField, 1, 30, 5);
    RGP_EditorGUIFieldRowCenteredPushWidget(ctx, &rowField);
    nk_label(ctx, title, alignment);
    RGP_EditorGUIFieldRowEnd(ctx);
}

void RGP_EditorGUIFieldSubtitle(struct nk_context* ctx, const char* title, enum nk_text_alignment alignment)
{
    RGP_EditorFieldCenteredRow_t rowField;
    RGP_EditorGUIFieldRowCenteredStart(ctx, &rowField, 1, 30, 10);
    RGP_EditorGUIFieldRowCenteredPushWidget(ctx, &rowField);
    nk_label(ctx, title, alignment);
    RGP_EditorGUIFieldRowEnd(ctx);
}

void RGP_EditorGUIFieldText(struct nk_context* ctx, const char* title, enum nk_text_alignment alignment)
{
    nk_label(ctx, title, alignment);
}

void RGP_EditorGUIFieldAnimPanelStart(struct nk_context* ctx, RGP_EditorFieldAnimPanel_t* outAnimInfo, float maxHeight, float speedFactor)
{
    RGP_ASSERT(ctx != NULL, "ctx should not be NULL");
    RGP_ASSERT(outAnimInfo != NULL, "outAnimInfo should not be NULL");

    outAnimInfo->maxHeight = maxHeight;
    outAnimInfo->animSpeed = speedFactor;
}

void RGP_EditorGUIFieldAnimPanelPushCtx(struct nk_context* ctx, RGP_EditorScene_t* scene, RGP_EditorFieldAnimPanel_t* animInfo)
{
    struct nk_panel* panel = nk_window_get_panel(ctx);
    struct nk_vec2 size = nk_window_get_content_region_size(ctx);
    if(panel)
    {
        animInfo->minHeight = panel->header_height;
    }

    animInfo->height = ILDA_clamp(animInfo->height, animInfo->minHeight, animInfo->maxHeight);

    if(animInfo->shouldBeOpen)
    {
        if(animInfo->height < animInfo->maxHeight)
        {
            animInfo->height += animInfo->animSpeed * RGP_GraphGetAppDeltaTime(scene);
        }
    }
    else
    {
        if(animInfo->height > animInfo->minHeight)
        {
            animInfo->height -= animInfo->animSpeed * RGP_GraphGetAppDeltaTime(scene);
        }
    }
}

void RGP_EditorGUIFieldAnimPanelUpdate(struct nk_context* ctx, RGP_EditorFieldAnimPanel_t* animInfo, Bool shouldBeOpen)
{
    animInfo->shouldBeOpen = shouldBeOpen;
    if(shouldBeOpen)
    {
        animInfo->isAnimInfoMenuOpen = 1;
    }
    else
    {
        if(animInfo->height <= animInfo->minHeight)
        {
            animInfo->isAnimInfoMenuOpen = 0;
        }
    }
}

void RGP_EditorGUIFieldAnimPanelEnd(struct nk_context* ctx, RGP_EditorFieldAnimPanel_t* animInfo)
{

}
