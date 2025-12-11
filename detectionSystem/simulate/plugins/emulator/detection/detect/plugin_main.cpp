#include "framework/framework_plugin.h"
#include "detectform.h"

int32_t plugin_module_level()
{
    return 0;
}

const char *plugin_module_name()
{
    return "Detect Emulator";
}

const char *plugin_module_desc()
{
    return "Detect Emulator";
}

static Coroutine<void> init()
{
	EmulatorManager::getInstance()->addEmulatorBuilder("myDetect",
		[](int index)
		{return new DetectForm(index); });

    co_return;
}

static Coroutine<void> run()
{
    co_return;
}

static Coroutine<void> stop()
{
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
    return true;
}
