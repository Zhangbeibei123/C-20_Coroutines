#include "framework/framework_plugin.h"

#include "mainwindow.h"

int32_t plugin_module_level()
{
    return INT32_MAX;
}

const char *plugin_module_name()
{
    return "mainwindow";
}

const char *plugin_module_desc()
{
    return "case mainwindow";
}

static Coroutine<void> init()
{
    co_await MainWindow::getInstance()->init();
    co_return;
}

static Coroutine<void> run()
{
    MainWindow::getInstance()->run();
    co_return;
}

static Coroutine<void> stop()
{
    co_await MainWindow::getInstance()->stop();
    co_return;
}

bool plugin_module_load(struct FrameworkModule *m)
{
    m->init = init;
    m->run = run;
    m->stop = stop;

    return true;
}

bool plugin_module_unload(struct FrameworkModule *m)
{
    // main 
    delete MainWindow::getInstance();
    return true;
}
