#include "Application.h"
#include "GUILayer/GUILayer.h"
#include "Utils/ThreadPool.h"
#include "Window/Window.h"
#include <time.h>

#define NK_INCLUDE_FONT_BAKING
#include <nuklear.h>

#include <glad/glad.h>
#include <GLFW/glfw3.h>
#include "GUILayer/nuklearGlfwGL3.h"


struct RGP_ApplicationWorker_s
{
    RGP_ApplicationWorkerInfo_t info;
    RGP_AppWorkerID id;
};

static RGP_AppWorkerID s_RGP_LastAppWorkerID = 0;

void RGP_AppInit(RGP_Application_t* app)
{
    RGP_ASSERT(app != NULL, "app should not be NULL");

    if(!RGP_WindowInitializeAPI())
    {
        RGP_ASSERT(0, "API initialization failed");
        return;
    }
    RGP_LOG_SUCCESS("Application initialized");

    if(!RGP_WindowCreate(&app->window, app, 1200, 720, "RGP", RGP_AppHandleEvent))
    {
        RGP_ASSERT(0, "Window creation failed");
        return;
    }

    RGP_RendererInit(&app->rdrD, &app->window);
    RGP_GuiInit(&app->window);

    app->threadPool = RGP_ThreadCreate(RGP_ThreadMaxAmount());

    RGP_AppInitWorkerList(app);

    app->isRunning = 1;
    app->fpsTarget = 60.f;
}

void RGP_AppShutdown(RGP_Application_t* app)
{
    RGP_ASSERT(app != NULL, "app should not be NULL");
    RGP_AppShutdownWorkerList(app);

    RGP_ThreadDestroy(app->threadPool);

    RGP_GuiShutdown();

    RGP_RendererShutdown(&app->rdrD);

    RGP_WindowDestroy(&app->window);

    RGP_LOG_SUCCESS("Application shutdowned");
}

void RGP_AppHandleEvent(RGP_Application_t* app, RPG_WindowEventType eventType, void* eventData)
{
    if(eventType == RPG_WINDOW_EVENT_TYPE_CLOSE)
    {
        RGP_AppStop(app);
        return;
    }

    if(RGP_GUIHandleEvent(&app->window, eventType, eventData))
    {
        return;
    }

    for(int32_t i = 0; i < app->workerCount; ++i)
    {
        RGP_ApplicationWorkerInfo_t* info = &app->workerList[i].info;
        if(info->eventCallback)
        {
            if(info->eventCallback(info->data, eventType, eventData))
            {
                break;
            }
        }
    }
}

void RGP_AppInitWorkerList(RGP_Application_t* app)
{
    RGP_ASSERT(app != NULL, "app should not be NULL");

    pthread_mutex_init(&app->appMtx, NULL);

    app->workerList = RGP_ListInit(4, *app->workerList);
    app->workerCount = 0;

    app->taskList = RGP_ListInit(4, *app->taskList);
    app->taskCount = 0;

    RGP_LOG_SUCCESS("App workers and tasks initialized");
}

RGP_AppWorkerID RGP_AppAddWorker(RGP_Application_t* app, const RGP_ApplicationWorkerInfo_t* workerInfo)
{
    RGP_ASSERT(app != NULL && workerInfo != NULL, "app and worker should not be NULL");
    pthread_mutex_lock(&app->appMtx);

    RGP_AppWorkerID id = s_RGP_LastAppWorkerID++;
    RGP_ApplicationWorker_t worker =
    {
        .info = *workerInfo,
        .id = id
    };
    RGP_ListAddCpy(app->workerList, &worker);
    ++app->workerCount;

    pthread_mutex_unlock(&app->appMtx);

    if(workerInfo->initCallback)
    {
        if(workerInfo->needsThread)
        {
            RGP_ThreadAddWork(app->threadPool, workerInfo->initCallback, workerInfo->data);
        }
        else
        {
            workerInfo->initCallback(workerInfo->data); //needs to be last in case of recursive additional worker
        }
    }

    return id;
}

int32_t RGP_AppQueryWorkerItByID(const RGP_Application_t* app, RGP_AppWorkerID id)
{
    RGP_ASSERT(app != NULL, "app should not be NULL");

    for(int32_t i = 0; i < app->workerCount; ++i)
    {
        if(app->workerList[i].id == id)
        {
            return i;
        }
    }

    return -1;//not an ID
}

void RGP_AppAddTask(RGP_Application_t* app, const RGP_ApplicationTask_t* task)
{
    RGP_ASSERT(app != NULL && task != NULL, "app and task should not be NULL");

    pthread_mutex_lock(&app->appMtx);

    RGP_ListAddCpy(app->taskList, task);
    ++app->taskCount;

    pthread_mutex_unlock(&app->appMtx);
}

struct RGP_AppWorkerRemoveData
{
    RGP_Application_t* app;
    RGP_AppWorkerID id;
};

static void RGP_AppRemoveWorkerTaskCallback(struct RGP_AppWorkerRemoveData* data)
{
    RGP_ASSERT(data && data->app != NULL, "app should not be NULL");

    int32_t id = RGP_AppQueryWorkerItByID(data->app, data->id);
    RGP_ApplicationWorkerInfo_t* info = &data->app->workerList[id].info;
    if(info->shutdownCallback)
    {
        info->shutdownCallback(info->data);
    }
    RGP_ListRemoveAt(data->app->workerList, id, 1);
    --data->app->workerCount;
    free(data);
}

void RGP_AppRemoveWorker(RGP_Application_t* app, RGP_AppWorkerID workerID)
{
    RGP_ASSERT(app != NULL, "app not be NULL");
    RGP_ASSERT(workerID > RGP_APP_INVALID_ID && workerID <= s_RGP_LastAppWorkerID, "workerID is invalid");

    struct RGP_AppWorkerRemoveData* dataPtr = malloc(sizeof(*dataPtr));
    dataPtr->app = app;
    dataPtr->id = workerID;

    RGP_ApplicationTask_t task =
    {
        .callback = (RGP_RoutineFunc_t)RGP_AppRemoveWorkerTaskCallback,
        .data = dataPtr,
        .needsThread = 0
    };
    RGP_AppAddTask(app, &task);

}

void RGP_AppShutdownWorkerList(RGP_Application_t* app)
{
    RGP_ASSERT(app != NULL, "app should not be NULL");

    for(int32_t i = app->workerCount - 1; i >= 0; --i)//shutdown in LIFO
    {
        RGP_ApplicationWorkerInfo_t* workerInfo = &app->workerList[i].info;
        if(workerInfo->shutdownCallback)
        {
            //not thread for the las shutdown to ensure destruction order
            workerInfo->shutdownCallback(workerInfo->data);
        }
    }

    RGP_AppProcessTasks(app);

    app->taskCount = 0;
    RGP_ListDelete(app->taskList);

    app->workerCount = 0;
    RGP_ListDelete(app->workerList);

    pthread_mutex_destroy(&app->appMtx);

    RGP_LOG_SUCCESS("App workers shutdowned");
}

void RGP_AppProcessWorkers(RGP_Application_t* app)
{
    for(int32_t i = 0; i < app->workerCount; ++i)
    {
        RGP_ApplicationWorkerInfo_t* workerInfo = &app->workerList[i].info;
        if(workerInfo->updateCallback)
        {
            if(workerInfo->needsThread)
            {
                RGP_ThreadAddWork(app->threadPool, (RGP_RoutineFunc_t)workerInfo->updateCallback, workerInfo->data);
            }
            else
            {
                workerInfo->updateCallback(workerInfo->data);
            }
        }
    }
}

void RGP_AppProcessTasks(RGP_Application_t* app)
{
    if(app->taskCount == 0)
    {
        return;
    }

    for(int32_t i = 0; i < app->taskCount; ++i)
    {
        RGP_ApplicationTask_t* worker = &app->taskList[i];
        if(worker->callback)
        {
            if(worker->needsThread)
            {
                RGP_ThreadAddWork(app->threadPool, (RGP_RoutineFunc_t)worker->callback, worker->data);
            }
            else
            {
                worker->callback(worker->data);
            }
        }
    }

    pthread_mutex_lock(&app->appMtx);
    app->taskCount = 0;
    RGP_ListClear(app->taskList);
    pthread_mutex_unlock(&app->appMtx);
}

void RGP_AppStartDeltaTime(RGP_Application_t* app)
{
    app->deltaTime = 1.f / app->fpsTarget;
    struct timespec time;
    timespec_get(&time, TIME_MONOTONIC);
    app->beginTick = time.tv_nsec;
}

void RGP_AppProcessDeltaTime(RGP_Application_t* app)
{
    struct timespec time;
    timespec_get(&time, TIME_MONOTONIC);

    int64_t endTick = time.tv_nsec;

    if(endTick < app->beginTick)
    {
        app->beginTick = endTick;
        return;
    }

    app->deltaTime = (float)(endTick - app->beginTick) / 1000000000.f;

    if(app->deltaTime > 1.0f)
    {
        RGP_LOG_WARNING("deltatime %f had to be reset to the fps target base", app->deltaTime);
        app->deltaTime = 1 / app->fpsTarget;
    }

    app->beginTick = endTick;
}

void RGP_AppRun(RGP_Application_t* app)
{
    RGP_AppStartDeltaTime(app);
    RGP_LOG_SUCCESS("Application started");

    while(app->isRunning)
    {
        RGP_WindowPoll();

        RGP_RendererClear(&app->rdrD);
        RGP_GuiBegin();

        RGP_AppProcessWorkers(app);

        RGP_ThreadWait(app->threadPool);
        RGP_GuiEnd(&app->window);

        RGP_WindowSwapBuffers(&app->window);

        RGP_AppProcessTasks(app);

        RGP_AppProcessDeltaTime(app);
    }
}

void RGP_AppStop(RGP_Application_t* app)
{
    RGP_LOG_SUCCESS("Application stopped");
    app->isRunning = 0;
}
