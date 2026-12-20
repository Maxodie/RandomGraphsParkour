#include "Editor/Nuklear/EditorGUIFields.h"
#include <nuklear.h>

void RGP_EditorGUIFieldPushDefaultStyle(struct nk_context* ctx)
{
    struct nk_style* s = &ctx->style;
    s->window.border = 4.f;
    nk_style_push_color(ctx, &s->window.background, nk_rgba(193, 193, 193, 255));
    nk_style_push_color(ctx, &s->window.border_color, nk_rgba(165, 159, 128, 255));
    nk_style_push_style_item(ctx, &s->window.fixed_background, nk_style_item_color(nk_rgba(193, 193, 193, 255)));
    nk_style_push_style_item(ctx, &s->window.header.active, nk_style_item_color(nk_rgba(130, 124, 104, 255)));
    nk_style_push_color(ctx, &s->window.header.label_active, nk_rgba(15, 15, 15, 255));

    nk_style_push_color(ctx, &s->text.color, nk_rgba(15, 15, 15, 255));
}

void RGP_EditorGUIFieldPopDefaultStyle(struct nk_context* ctx)
{
    nk_style_pop_color(ctx);
    nk_style_pop_color(ctx);
    nk_style_pop_style_item(ctx);
    nk_style_pop_style_item(ctx);
    nk_style_pop_color(ctx);
    nk_style_pop_color(ctx);
}

void RGP_EditorGUIFieldSlider(struct nk_context* ctx, const char* title, float rowWidth, float min, float* value, float max, float step)
{
    nk_layout_row_begin(ctx, NK_STATIC, 30, 2);
    {
        char arcProb[512];
        RGP_StringFormat(arcProb, 512, "%s%.1f", title, *value);

        nk_layout_row_push(ctx, rowWidth);
        nk_label(ctx, arcProb, NK_TEXT_LEFT);
        nk_slider_float(ctx, min, value, max, step);
    }

    nk_layout_row_end(ctx);
}

void RGP_EditorGUIFieldFloatInput(struct nk_context* ctx, const char* title, float width, float min, float* value, float max)
{
    nk_layout_row_begin(ctx, NK_STATIC, 30, 2);
    {
        nk_layout_row_push(ctx, width);
        nk_property_float(ctx, title, -FLT_MAX, value, FLT_MAX, 0.1f, 0.1f);
    }
    nk_layout_row_end(ctx);
}

void RGP_EditorGUIFieldVec2Input(struct nk_context* ctx, const char* titleX, const char* titleY, float width, float min, float* x, float* y, float max)
{
    RGP_EditorGUIFieldFloatInput(ctx, titleX, width, min, x, max);
    RGP_EditorGUIFieldFloatInput(ctx, titleY, width, min, y, max);
}

void RGP_EditorGUIFieldColorInput(struct nk_context* ctx, const char* title, ILDA_vector3f* color, float width)
{
    struct nk_colorf nkcolor = {.r = color->x, .g = color->y, .b = color->z, 1.f};
    nk_layout_row_dynamic(ctx, 30, 1);
    if (nk_combo_begin_color(ctx, nk_rgb_cf(nkcolor), nk_vec2(240, width)))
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
}
