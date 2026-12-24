#include "Core.h"
#include "Application.h"
#include "Editor/GraphLoop.h"

int main(int argc, char** argv)
{
    RGP_Application_t app;
    RGP_AppInit(&app);

    RGP_EditorScene_t graphScene = { };
    graphScene.app = &app;
    RGP_ApplicationWorkerInfo_t applicationWorker =
    {
        .initCallback = (RGP_RoutineFunc_t)RGP_EditorInit,
        .eventCallback = (RGP_WindowEventCallback_t)RGP_EditorEvent,
        .updateCallback = (RGP_RoutineFunc_t)RGP_EditorUpdate,
        .shutdownCallback = (RGP_RoutineFunc_t)RGP_EditorShutdown,
        .data = &graphScene,
        .needsThread = 0
    };

    RGP_AppAddWorker(&app, &applicationWorker);

    RGP_AppRun(&app);
    RGP_AppShutdown(&app);

    return 0;
}
