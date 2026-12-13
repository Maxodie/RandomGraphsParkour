#include "Window/Window.h"
#include "Log/Log.h"
#include <glad/glad.h>
#include <GLFW/glfw3.h>

static void RGP_WindowRrrorCallback(int32_t error, const char* desc)
{
    RGP_LOG_ERROR("GLFW error : %s", desc);
}

static void RGP_WindowOnScroll(GLFWwindow* native, double xoffset, double yoffset)
{
    RGP_Window_t* window = (RGP_Window_t*)glfwGetWindowUserPointer(native);

    if(window->EventCallback)
    {
        RGP_WindowEventScroll_t data = { .xoffset = xoffset, .yoffset = yoffset };
        window->EventCallback(window->ctx, RPG_WINDOW_EVENT_TYPE_SCROLL, &data);
    }
    else
    {
        RGP_LOG_WARNING("Window event callback is NULL");
    }
}

static void RGP_WindowOnMouseBtn(GLFWwindow* native, int button, int action, int mods)
{
    RGP_Window_t* window = (RGP_Window_t*)glfwGetWindowUserPointer(native);

    if(window->EventCallback)
    {
        RGP_WindowEventMouse_t data = { .button = button, .action = action, .mods = mods };
        window->EventCallback(window->ctx, RPG_WINDOW_EVENT_TYPE_MOUSE, &data);
    }
    else
    {
        RGP_LOG_WARNING("Window event callback is NULL");
    }
}

static void RGP_WindowOnCursorPos(GLFWwindow* native, double x, double y)
{
    RGP_Window_t* window = (RGP_Window_t*)glfwGetWindowUserPointer(native);

    if(window->EventCallback)
    {
        RGP_WindowEventCursorPos_t data = { .x = x, .y = y };
        window->EventCallback(window->ctx, RPG_WINDOW_EVENT_TYPE_CURSOR_POS, &data);
    }
    else
    {
        RGP_LOG_WARNING("Window event callback is NULL");
    }
}

static void RGP_WindowCharCallback(GLFWwindow* native, unsigned int codepoint)
{
    RGP_Window_t* window = (RGP_Window_t*)glfwGetWindowUserPointer(native);

    if(window->EventCallback)
    {
        RGP_WindowEventChar_t data = { .codepoint = codepoint };
        window->EventCallback(window->ctx, RPG_WINDOW_EVENT_TYPE_CHAR, &data);
    }
    else
    {
        RGP_LOG_WARNING("Window event callback is NULL");
    }
}

static void RGP_WindowKeyCallback(GLFWwindow* native, int key, int scancode, int action, int mods)
{
    RGP_Window_t* window = (RGP_Window_t*)glfwGetWindowUserPointer(native);

    if(window->EventCallback)
    {
        RGP_WindowEventKey_t data = { .key = key, .scancode = scancode, .action = action, .mods = mods };
        window->EventCallback(window->ctx, RPG_WINDOW_EVENT_TYPE_KEY, &data);
    }
    else
    {
        RGP_LOG_WARNING("Window event callback is NULL");
    }
}

static void RGP_WindowCloseCallback(GLFWwindow* native)
{
    RGP_Window_t* window = (RGP_Window_t*)glfwGetWindowUserPointer(native);

    if(window->EventCallback)
    {
        window->EventCallback(window->ctx, RPG_WINDOW_EVENT_TYPE_CLOSE, NULL);
    }
    else
    {
        RGP_LOG_WARNING("Window event callback is NULL");
    }
}

Bool RGP_WindowInitializeAPI()
{
    Bool result = glfwInit() == GLFW_TRUE;
    glfwSetErrorCallback(RGP_WindowRrrorCallback);
    return result;
}

Bool RGP_WindowCreate(
        RGP_Window_t* outWindow, RGP_Application_t* application,
        int32_t width, int32_t height, const char* name,
        RGP_WindowAppEventCallback_t eventCallback
        )
{
    RGP_ASSERT(outWindow != NULL, "outWindow should not be NULL");
    RGP_ASSERT(application != NULL, "application should not be NULL");

    memset(outWindow, 0, sizeof(RGP_Window_t));

    glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);

    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);

    outWindow->native = glfwCreateWindow(width, height, name, NULL, NULL);
    if(!outWindow->native)
    {
        RGP_ASSERT(0, "outWindow should not be NULL");
        return 0;
    }
    outWindow->ctx = application;
    outWindow->width = width;
    outWindow->height = height;
    outWindow->name = name;
    outWindow->EventCallback = eventCallback;

    glfwSetWindowUserPointer(outWindow->native, (void*)outWindow);

    glfwSetWindowCloseCallback(outWindow->native, RGP_WindowCloseCallback);
    glfwSetMouseButtonCallback(outWindow->native, RGP_WindowOnMouseBtn);
    glfwSetCursorPosCallback(outWindow->native, RGP_WindowOnCursorPos);
    glfwSetScrollCallback(outWindow->native, RGP_WindowOnScroll);
    glfwSetCharCallback(outWindow->native, RGP_WindowCharCallback);
    glfwSetKeyCallback(outWindow->native, RGP_WindowKeyCallback);

    glfwMakeContextCurrent(outWindow->native);

    gladLoadGLLoader((GLADloadproc) glfwGetProcAddress);

    const GLubyte * version = glGetString(GL_VERSION);
    RGP_LOG_TRACE("OpenGL Version : %s", version);

    RGP_LOG_SUCCESS("Window created");
    return 1;
}

void RGP_WindowDestroy(RGP_Window_t* window)
{
    RGP_ASSERT(window != NULL, "window should not be NULL");

    glfwSetCursor(window->native, window->native);
	glfwDestroyWindow(window->native);
	glfwTerminate();

    RGP_LOG_SUCCESS("Window destroyed");
}

void RGP_WindowPoll()
{
	glfwPollEvents();
}

void RGP_WindowSwapBuffers(RGP_Window_t* window)
{
	glfwSwapBuffers(window->native);
}

void RGP_WindowGetMousePos(RGP_Window_t* window, ILDA_vector2d* outPos)
{
    RGP_ASSERT(window != NULL, "window must not be NULL");
    RGP_ASSERT(outPos != NULL, "outPos must not be NULL");
    glfwGetCursorPos(window->native, &outPos->x, &outPos->y);
}
