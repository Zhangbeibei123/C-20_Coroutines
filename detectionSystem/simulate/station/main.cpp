#include "co/co_coroutine.h"
#include "log/YULog.h"
#include "exe_utils.h"
#include "file_utils.h"
#include "framework/framework.h"

#include <Windows.h>
#include <WinSock2.h>

#include <QApplication>
#include <QTimer>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    WSAData version;
    WSAStartup(WINSOCK_VERSION, &version);

    setLoopThread();

    WorkerGlobal::init();

    // init log
    std::string logPath = ExeUtils::getExeDirPath() + "\\..\\日志文件";
    FileUtils::createDirs(logPath);
    YULog::init(logPath.c_str(), LOG_LEVEL_DEBUG);

    // init loop
    Loop *loop = threadLoop();
    loopInit(loop);

    // init framework
    auto f = frameworkInstance(); 
    frameworkInit(f, ExeUtils::getExeDirPath(), "Plugin");

    // run once per 5 seconds
    QTimer timer;
    QObject::connect(&timer, &QTimer::timeout, [loop]()
                     { loopRunOnce(loop); });
    timer.setInterval(5);
    timer.start();

    // quit to stop
    QObject::connect(&app, &QApplication::aboutToQuit, [f]()
                     { frameworkStop(f); });

    app.exec();

    loopRun(loop);

    loopClose(loop);

    frameworkFree(f);

    YULog::release();

    WorkerGlobal::release();

    WSACleanup();

    return 0;
}
