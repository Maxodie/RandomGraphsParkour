#pragma once
#include "Core.h"
#include "Window/Window.h"
#include <Renderer/Renderer.h>

typedef int32_t RGP_AppWorkerID;
typedef struct RGP_ApplicationWorker_s RGP_ApplicationWorker_t;
#define RGP_APP_INVALID_ID (-1)

typedef struct RGP_ApplicationWorkerInfo_s
{
    RGP_RoutineFunc_t initCallback;
    RGP_WindowEventCallback_t eventCallback;
    RGP_RoutineFunc_t updateCallback;
    RGP_RoutineFunc_t shutdownCallback;
    void* data;
    Bool needsThread;
} RGP_ApplicationWorkerInfo_t;

typedef struct RGP_ApplicationTask_s
{
    RGP_RoutineFunc_t callback;
    void* data;
    Bool needsThread;
} RGP_ApplicationTask_t;

struct RGP_Application_s
{
    RGP_Window_t window;
    RGP_RendererData_t rdrD;

    RGP_ApplicationWorker_t* workerList;
    RGP_ApplicationTask_t* taskList;
    int32_t workerCount;
    int32_t taskCount;

    RGP_ThreadPool_t* threadPool;

    float deltaTime;
    float fpsTarget;
    int64_t beginTick;

    pthread_mutex_t appMtx;
    Bool isRunning;
};

void RGP_AppInit(RGP_Application_t* app);
void RGP_AppShutdown(RGP_Application_t* app);

void RGP_AppHandleEvent(RGP_Application_t* app, RPG_WindowEventType eventType, void* eventData);

void RGP_AppInitWorkerList(RGP_Application_t* app);
void RGP_AppShutdownWorkerList(RGP_Application_t* app);

RGP_AppWorkerID RGP_AppAddWorker(RGP_Application_t* app, const RGP_ApplicationWorkerInfo_t* workerInfo);
int32_t RGP_AppQueryWorkerItByID(const RGP_Application_t* app, RGP_AppWorkerID id);
void RGP_AppAddTask(RGP_Application_t* app, const RGP_ApplicationTask_t* task);
void RGP_AppRemoveWorker(RGP_Application_t* app, RGP_AppWorkerID workerID);

void RGP_AppProcessWorkers(RGP_Application_t* app);
void RGP_AppProcessTasks(RGP_Application_t* app);

void RGP_AppStartDeltaTime(RGP_Application_t* app);
void RGP_AppProcessDeltaTime(RGP_Application_t* app);

void RGP_AppRun(RGP_Application_t* app);
void RGP_AppStop(RGP_Application_t* app);
