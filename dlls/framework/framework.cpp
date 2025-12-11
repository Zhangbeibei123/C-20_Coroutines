#include "framework.h"

#include "utils/dll_utils.h"
#include "utils/file_utils.h"

#include "log/YULog.h"

#define FRAMEWORK_LOG(level) LOG_LINE(level, "Framework")
#define FRAMEWORK_TRANCE(...) FRAMEWORK_LOG(LOG_LEVEL_TRANCE)
#define FRAMEWORK_DEBUG(...) FRAMEWORK_LOG(LOG_LEVEL_DEBUG)
#define FRAMEWORK_INFO(...) FRAMEWORK_LOG(LOG_LEVEL_INFO)
#define FRAMEWORK_WARNING(...) FRAMEWORK_LOG(LOG_LEVEL_WARNING)
#define FRAMEWORK_ERROR(...) FRAMEWORK_LOG(LOG_LEVEL_ERROR)
#define FRAMEWORK_FATAL(...) FRAMEWORK_LOG(LOG_LEVEL_FATAL)

static bool frameworkLoadPlugin(Framework *f, const char *path)
{
    void *dll = DllUtils::dllOpen(path, 0);
    if (dll == nullptr)
    {
        FRAMEWORK_WARNING() << "Open Library Failure! "
                            << "Path: " << path << "Error Code: " << GetLastError();
        return false;
    }

    FrameworkModule m;
    m.dll = dll;
    m.path = path;
    m.level = (int32_t(*)())DllUtils::dllSymbol(dll, "plugin_module_level");
    m.name = (const char *(*)())DllUtils::dllSymbol(dll, "plugin_module_name");
    m.desc = (const char *(*)())DllUtils::dllSymbol(dll, "plugin_module_desc");
    m.load = (bool (*)(struct FrameworkModule *))DllUtils::dllSymbol(dll, "plugin_module_load");
    m.unload = (bool (*)(struct FrameworkModule *))DllUtils::dllSymbol(dll, "plugin_module_unload");
    m.init = nullptr;
    m.run = nullptr;
    m.stop = nullptr;

    if (m.load == nullptr || !m.load(&m))
    {
        FRAMEWORK_WARNING() << "Load Library Failure! "
                            << "Path: " << path;
        DllUtils::dllClose(dll);
        return false;
    }

    f->modules.emplace_back(m);

    return true;
}

static void frameworkLoadPlugins(Framework *f, const char *dirPath, const char *tag)
{
    std::vector<std::string> plugins = FileUtils::getAllFilePaths(dirPath, ".dll");
    for (auto &plugin : plugins)
    {
        if (plugin.find(tag) == std::string::npos)
        {
            continue;
        }

        frameworkLoadPlugin(f, plugin.c_str());
    }

    FRAMEWORK_INFO() << "Load Library Finish! "
                     << "Size: " << f->modules.size();
    for (auto &m : f->modules)
    {
        FRAMEWORK_INFO() << "Module Info"
                         << " Path: " << m.path
                         << " Name: " << m.name()
                         << " Desc: " << m.desc();
    }
}

static void frameworkUnLoadModules(Framework *f)
{
    for (auto &m : f->modules)
    {
        if (m.unload != nullptr)
        {
            m.unload(&m);
        }
    }
}

static void frameworkFreeModules(Framework *f)
{
    for (auto &m : f->modules)
    {
        DllUtils::dllClose(m.dll);
    }
}

static Coroutine<void> initModule(Framework *f)
{
    int32_t curLevel = INT32_MAX;

    std::vector<FrameworkModule*> initModules;
    std::vector<Coroutine<void>> initCoros;
    for (auto &m : f->modules)
    {
        auto level = m.level();

        if (level > curLevel)
        {
            for (int i = 0; i < initCoros.size(); i++)
            {
                auto &coro = initCoros[i];
                co_await coro;
                auto &m = initModules[i];
                FRAMEWORK_INFO() << "name:" << m->name() << " desc:" << m->desc() << " 初始化完成";
                std::cout << "name:" << m->name() << " desc:" << m->desc() << " 初始化完成" << std::endl;
            }

            initCoros.clear();
            initModules.clear();
        }

        curLevel = level;
        FRAMEWORK_INFO() << "name:" << m.name() << " desc:" << m.desc() << " 正在初始化......";
        std::cout << "name:" << m.name() << " desc:" << m.desc() << " 正在初始化......" << std::endl;
        initCoros.emplace_back(m.init());
        initModules.emplace_back(&m);
    }

    for (int i = 0; i < initCoros.size(); i++)
    {
        auto &coro = initCoros[i];
        co_await coro;
        auto &m = initModules[i];
        FRAMEWORK_INFO() << "name:" << m->name() << " desc:" << m->desc() << " 初始化完成";
        std::cout << "name:" << m->name() << " desc:" << m->desc() << " 初始化完成" << std::endl;
    }
    initCoros.clear();
    initModules.clear();

    std::cout << "----------插件初始化完成------------" << std::endl;
}

static Coroutine<void> runModule(Framework *f)
{
    std::vector<Coroutine<void>> stopCoros;
    for (auto &m : f->modules)
    {
        stopCoros.emplace_back(m.run());
    }

    for (auto &coro : stopCoros)
    {
        co_await coro;
    }
}

static Coroutine<void> stopModule(Framework *f)
{
    int curLevel = INT32_MIN;
    std::vector<FrameworkModule*> stopModules;
    std::vector<Coroutine<void>> stopCoros;
    for (auto it = f->modules.rbegin(); it != f->modules.rend(); it++)
    {
        auto &m = *it;

        auto level = m.level();
        if (level < curLevel)
        {
            for (int i = 0; i < stopCoros.size(); i++)
            {
                auto &coro = stopCoros[i];
                co_await coro;
                auto &m = stopModules[i];
                FRAMEWORK_INFO() << "name:" << m->name() << " desc:" << m->desc() << " 停止完成";
                std::cout << "name:" << m->name() << " desc:" << m->desc() << " 停止完成" << std::endl;
            }

            stopCoros.clear();
            stopModules.clear();
        }

        curLevel = level;
        FRAMEWORK_INFO() << "name:" << m.name() << " desc:" << m.desc() << " 正在停止......";
        std::cout << "name:" << m.name() << " desc:" << m.desc() << " 正在停止......" << std::endl;
        stopCoros.emplace_back(m.stop());
        stopModules.emplace_back(&m);
    }

    for (int i = 0; i < stopCoros.size(); i++)
    {
        auto &coro = stopCoros[i];
        co_await coro;
        auto &m = stopModules[i];
        FRAMEWORK_INFO() << "name:" << m->name() << " desc:" << m->desc() << " 停止完成";
        std::cout << "name:" << m->name() << " desc:" << m->desc() << " 停止完成" << std::endl;
    }
    stopCoros.clear();
    stopModules.clear();
}

static Coroutine<void> init(Framework *f, std::string pluginDirPath, std::string tag)
{
    f->pluginDirPath = std::move(pluginDirPath);
    // 加载指定的动态库
    frameworkLoadPlugins(f, f->pluginDirPath.c_str(), tag.c_str());

    std::sort(f->modules.begin(), f->modules.end(), [](auto &l, auto &r)
              { return l.level() < r.level(); });

    co_await initModule(f);

    co_await runModule(f);
}

static Coroutine<void> stop(Framework *f)
{
    FRAMEWORK_INFO() << "Framework Stop!";

    co_await stopModule(f);    

    FRAMEWORK_INFO() << "Framework Stop Success ^_^";

    co_return;
}

Framework *frameworkInstance()
{
    static Framework g_instance;
    return &g_instance;
}

void frameworkInit(Framework *f, std::string pluginDirPath, std::string tag)
{
    // 加载包含TAG的dll
    init(f, std::move(pluginDirPath), std::move(tag));
}

void frameworkStop(Framework *f)
{
    setLoopStop();
    stop(f);
}

void frameworkFree(Framework *f)
{
    FRAMEWORK_INFO() << "Framework Free!";

    frameworkUnLoadModules(f);

    frameworkFreeModules(f);
    
    FRAMEWORK_INFO() << "Framework Free Success ^_^";
}
