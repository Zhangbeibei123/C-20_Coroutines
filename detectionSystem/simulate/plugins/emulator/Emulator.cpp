#include "Emulator.h"

struct EmulatorManager::Impl
{
    bool stopFlag;
    CoNotify stopNotify;
    std::vector<Coroutine<void>> stopCoros;

    std::vector<Emulator *> emulators;
    std::map<std::string, EmulatorBuilder> emulatorBuilders;
};

EmulatorManager *EmulatorManager::getInstance()
{
    static EmulatorManager *g_instance = new EmulatorManager();
    return g_instance;
}

EmulatorManager::EmulatorManager()
{
    m_impl = new Impl();
    m_impl->stopFlag = false;
}

EmulatorManager::~EmulatorManager()
{
    delete m_impl;
}

Coroutine<void> EmulatorManager::init()
{
    co_return;
}

Coroutine<void> EmulatorManager::run()
{
    co_return;
}

Coroutine<void> EmulatorManager::stop()
{
    if (m_impl->stopFlag)
    {
        co_return;
    }

    m_impl->stopFlag = true;
    m_impl->stopNotify.notify(true);

    for (auto &coro : m_impl->stopCoros)
    {
        co_await coro;
    }
    m_impl->stopCoros.clear();
    co_return;
}

void EmulatorManager::clearEmulators()
{
    m_impl->emulators.clear();
}

const std::vector<Emulator *> &EmulatorManager::emulators()
{
    return m_impl->emulators;
}

void EmulatorManager::addEmulator(Emulator *emulator)
{
    m_impl->emulators.emplace_back(emulator);
}

const std::map<std::string, EmulatorManager::EmulatorBuilder> &EmulatorManager::emulatorBuilders()
{
    return m_impl->emulatorBuilders;
}

void EmulatorManager::addEmulatorBuilder(const std::string &name, EmulatorBuilder builder)
{
    m_impl->emulatorBuilders[name] = builder;
}
