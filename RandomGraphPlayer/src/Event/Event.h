#pragma once
#include "Core.h"

typedef enum
{
    RPG_WINDOW_EVENT_TYPE_CLOSE,
    RPG_WINDOW_EVENT_TYPE_MOUSE,
    RPG_WINDOW_EVENT_TYPE_CURSOR_POS,
    RPG_WINDOW_EVENT_TYPE_SCROLL,
    RPG_WINDOW_EVENT_TYPE_CHAR,
    RPG_WINDOW_EVENT_TYPE_KEY,
    RPG_WINDOW_EVENT_TYPE_LEN
} RPG_WindowEventType;

typedef void (*RGP_WindowAppEventCallback_t)(RGP_Application_t* app, RPG_WindowEventType type, void* eventData);
typedef Bool (*RGP_WindowEventCallback_t)(void* ctx, RPG_WindowEventType type, void* eventData);

typedef struct RGP_WindowEventScroll_s
{
    double xoffset;
    double yoffset;
} RGP_WindowEventScroll_t;

typedef struct RGP_WindowEventMouse_s
{
    int32_t button;
    int32_t action;
    int32_t mods;
} RGP_WindowEventMouse_t;

typedef struct RGP_WindowEventCursorPos_s
{
    double x;
    double y;
} RGP_WindowEventCursorPos_t;

typedef struct RGP_WindowEventChar_s
{
    uint32_t codepoint;
} RGP_WindowEventChar_t;

typedef struct RGP_WindowEventKey_s
{
    int32_t key;
    int32_t scancode;
    int32_t action;
    int32_t mods;
} RGP_WindowEventKey_t;
