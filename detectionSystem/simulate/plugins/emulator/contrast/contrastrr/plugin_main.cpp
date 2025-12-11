#include "framework/framework_plugin.h"
#include "contrastform.h"

int32_t plugin_module_level()
{
    return 0;
}

const char *plugin_module_name()
{
    return "ZNDS_NC Emulator";
}

const char *plugin_module_desc()
{
    return "ZNDS_NC Emulator";
}

static Coroutine<void> init()
{
	EmulatorManager::getInstance()->addEmulatorBuilder("myContrast",
		[](int index)
		{return new ContrastForm(index); });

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
